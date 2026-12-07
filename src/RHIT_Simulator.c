/**
 * Rose-Hulman Institute of Technology
 * Commerical-off-the-Shelf (COTS) HNCell Model Simulator
 * 
 * Last Edited: Dec 6, 2026
 * 
 * File Responsibilities: 
 *      - Checks config file's and output file's validity.
 *      - Initializes simulation data structure.
 *      - Executes simulation.
 */

#include <math.h>
#include <omp.h>
#include "RHIT_Simulator.h"
#include <stdio.h>
#include <string.h>

// Enables CPU use of Fused Multiply-Add units
#pragma STDC FP_CONTRACT ON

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
    NeuroSoA *neuron_data[NUM_LIVE_NEUROSOA];
    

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

        // This should never change across live data structures, so read value before use.
        uint32_t num_neurons = neuron_data[0]->num_neurons;

        for (uint64_t TP = 1; TP <= simConfig.automaticTS; ++TP) {

            uint64_t r_soa = ((TP - 1) % NUM_LIVE_NEUROSOA); // Which NeuroSoA to read from
            uint64_t w_soa = (TP % NUM_LIVE_NEUROSOA);       // Which NeuroSoA to write to

            // Divide thread tasks
            if (tid == 1) {

                // Update Ionic State Variables

            }
            else if (tid == 2) {

                // Update Synaptic State Variables
            }
            else if (tid == 3) {

                // Computer Ionic Currents 
                for (uint32_t nid = 0; nid < num_neurons; ++nid) {

                    // Use vectorized for-loop to further parallelize gate updates
                    #pragma omp simd
                    for (uint16_t gate_idx = 0; gate_idx < NUM_ION_GATES; ++gate_idx) {

                        // Intermediate variables
                        simf_t gate_var = neuron_data[r_soa]->ion_gate_states[nid * NUM_ION_GATES + gate_idx];
                        simf_t tau_rec = computeTauRec(gate_idx) * simConfig.dt;
                        simf_t f_infin = computeFInfin(gate_idx);

                        // m_ion' = dt/tau(f_infinity - m_ion) + m_ion
                        simf_t update_step_1 = f_infin - gate_var;
                        simf_t updated_gate = SIMF_FMA(update_step_1, tau_rec, gate_var);

                        neuron_data[w_soa]->ion_gate_states[nid * NUM_ION_GATES + gate_idx] = updated_gate;
                    }
                }
            }
            else if (tid >= 4) {

                // Computer Synaptic Currents
                for (uint32_t nid = 0; nid < num_neurons; ++nid) {

                }
            }

            // Ensure all threads are finished before computing at next timestep.
            #pragma omp barrier

            // TODO: Write simulation data to output file.
            #pragma omp single
            {

            }
        }
    }
    
    return 0;
}