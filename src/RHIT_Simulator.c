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

#include <omp.h>
#include "RHIT_Simulator.h"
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
    SimConfig *simConfig = malloc(sizeof(SimConfig));
    NeuroSoA *neuronData[2] = malloc(2 * sizeof(NeuroSoA));

    int rc;
    if ((rc = importSimData(&neuronData[0], &simConfig, &argv[1])) != 0) {

        printf("ERROR: Error Code %d returned while importing simulation data.", rc);
        printf("(Use README.md for detailed explanation.)\n");
        return 1;
    }

    /* Simulation Execution */

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();

        for (uint64_t TP = 1; TP <= simConfig->automaticTS; ++TP) {

            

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