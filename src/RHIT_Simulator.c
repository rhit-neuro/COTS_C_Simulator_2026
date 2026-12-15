/**
 * Rose-Hulman Institute of Technology
 * Commerical-off-the-Shelf (COTS) HNCell Model Simulator
 * 
 * Last Edited: Dec 15, 2026
 * 
 * File Responsibilities: 
 *      - Checks config file's and output file's validity.
 *      - Initializes simulation data structure.
 *      - Executes simulation.
 */

#include <omp.h>
#include "RHIT_Simulator.h"
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>

/**
 * Application/Simulation Initialization
 */
int main(int argc, char *argv[]) {


    /* Argument Validation */

    // Check for proper number of arguments
    if (argc != 3) {

        printf("Usage: ./bin/RHIT_Simulator <config_file.extension> <output_file_name>");
        printf("(Example: './bin/RHIT_Simulator sim1.txt sim1_results')\n");
        return 1;
    }

    // Check second argument is valid config file.
    if ((strstr(argv[1], CONFIG_FILE_EXT)) == NULL)
    {
        printf("ERROR: Named file doesn't have file exntesion '%s'.\n", CONFIG_FILE_EXT);
        return 1;
    }

    // Check second argument has valid name length 
    if (strlen(argv[1]) > MAX_FILE_NAME - 1) {

        printf("ERROR: Config file name ('%s') has too long a name.\n", argv[1]);
        return 1;
    }

    // Check third argument has valid name length 
    if (strlen(argv[2]) > MAX_FILE_NAME - 1) {

        printf("ERROR: Output file name ('%s') has too long a name.\n", argv[1]);
        return 1;
    }

    /* Simulation Initialization */

    // Use config file to populate simulation initial conditions
    SimConfig simConfig;

    /*
     *  TODOS: 
     *      _ Determine how much additional memory is used (roughly)
     *        for each additional NeuroSoA in the neuronData array.
     *      - Provide clients with data of memory scaling - receive feedback.
     * 
     *  NOTES:
     *      - More elements allows simulation data to be calculated without
     *        needing to write to a file between each timestep.
     *      - Instead, gather a larger amount of simulation data, then 
     *        perform a dump of information into output file. (May increase
     *        overall speed.) 
     * 
     *  Currently, uses two "live" structs
     *  (Idx 0 => Current State, Idx 1 => Next State)
     */ 
    NeuroSoA *neuron_data[NEUROSOA_BUFSZ];
    

    int rc;
    if ((rc = importSimData(&neuron_data[0], &simConfig, argv[1], argv[2]))) {

        printf("ERROR: Error Code %d returned while importing simulation data.", rc);
        printf("(Use README.md for detailed explanation.)\n");
        return 1;
    }

    /* Simulation Execution */

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();

        uint32_t num_neurons = simConfig.num_neurons;

        for (uint64_t TP = 1; TP <= simConfig.automaticTS; ++TP) {

            uint64_t r_soa = ((TP - 1) % NEUROSOA_BUFSZ); // Which NeuroSoA to read from
            uint64_t w_soa = (TP % NEUROSOA_BUFSZ);       // Which NeuroSoA to write to

            // Cycle starts - wait until write buffers are empty
            if (!w_soa) {

                #pragma omp master
                {
                    while (atomic_load_explicit(&neuron_data[w_soa]->locked, memory_order_acquire))
                        CPU_PAUSE();
                }
                #pragma omp barrier
            }
            
            // Execute neuron computations
            #pragma omp for schedule(static) 
            for (uint64_t nid = 0; nid < num_neurons; ++nid) {

                // (1) Update Ionic Gate State Variables

                // Use vectorized for-loop to further parallelize gate updates
                #pragma omp simd
                for (uint64_t gate_idx = 0; gate_idx < NUM_ION_GATES; ++gate_idx) {

                    // Intermediate variables
                    simf_t gate_var = neuron_data[r_soa]->ion_gate_states[nid * NUM_ION_GATES + gate_idx];
                    simf_t tau_rec = computeTauRec(gate_idx) * simConfig.dt;
                    simf_t f_infin = computeFInfin(gate_idx);

                    // m_ion' = dt/tau(f_infinity - m_ion) + m_ion
                    simf_t update_step_1 = f_infin - gate_var;
                    simf_t updated_gate = SIMF_FMA(update_step_1, tau_rec, gate_var);

                    neuron_data[w_soa]->ion_gate_states[nid * NUM_ION_GATES + gate_idx] = updated_gate;
                }        

                // (2) Update Synapse State Variables


                // (3) Compute Ionic Currents

                simf_t ion_curs = 0.0;
                #pragma omp simd reduction(+:ion_curs)
                for (uint64_t ion_cur_idx = 0; ion_cur_idx < NUM_ION_CURRENTS; ++ion_cur_idx) {

                    simf_t max_cond = simConfig.ion_max_cond[nid * ion_cur_idx];

                    // g(V - E) ==> gV - gE ==> (g * V) - gE ==> (a * b) + c
                    // TODO: Embed the -1 into the reverse potentials on simulation initialization (maybe also the max_cond)
                    simf_t ion_cur = SIMF_FMA(max_cond, neuron_data[r_soa]->mem_voltage[nid], -1 * max_cond * simConfig.ion_rev_pot[nid * ion_cur_idx]);


                    // Assign 'm' gate
                    simf_t m_gate;
                    if (ion_cur_idx == LEAK_CURRENT_INDEX) {
                        m_gate = (simf_t)1.00;
                    }
                    else if (ion_cur_idx > LAST_DUAL_GATE_CUR) {
                        m_gate = neuron_data[r_soa]->ion_gate_states[nid * NUM_ION_GATES + (ion_cur_idx + NUM_DUAL_GATE_CUR)];
                    }
                    else {
                        m_gate = neuron_data[r_soa]->ion_gate_states[nid * NUM_ION_GATES + (ion_cur_idx << 1)];
                    }
                          
                    // Assign 'h' gate
                    simf_t h_gate = (ion_cur_idx > LAST_DUAL_GATE_CUR) ? (simf_t)1.00 : neuron_data[r_soa]->ion_gate_states[nid * NUM_ION_GATES + ((ion_cur_idx << 1) + 1)];

                    // Exponentiate 'm' gate
                    if (ion_cur_idx == FAST_SODIUM_INDEX) {
                        m_gate *= (m_gate * m_gate);
                    }
                    else if (ion_cur_idx != PERS_SODIUM_INDEX || ion_cur_idx != ACTV_POTASS_INDEX || ion_cur_idx != LEAK_CURRENT_INDEX) {
                         m_gate *= m_gate;
                    }

                    // Compute Ionic Current and Sum
                    ion_cur *= (m_gate * h_gate);
                    ion_curs += ion_cur;
                }

                // (4) Compute Synaptic Currents

                

                // (5) Reduction Sum on Currents
                
                

                // (6) Compute Membrane Voltage


                
                // (7) Compare Membrane Voltage Against Threshold Voltage

            }

            // Cycle end - Lock SOA and 
            #pragma omp master
            {

            }
        }
    }
    
    return 0;
}