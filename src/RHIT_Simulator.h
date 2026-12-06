/**
 * Rose-Hulman Institute of Technology
 * Commerical-off-the-Shelf (COTS) HNCell Model Simulator
 * 
 * Last Edited: Dec 2, 2026
 * 
 * File Responsibilities: 
 *      - Defines valid configuration ("config") file and output file extensions.
 *      - Allows easy switching between single- and double- precision floating point.
 *      - Defines data structures used in HNCell simulation.
 *      - Implements function calls used in HNCell simulation.
 */

#include <stdint.h>

/*
 *   Config File Extension
 *   (Only files with this extension will be accepted by the simulator.)
 */
#define CONFIG_FILE_EXT ".txt"

/*
 *   Output File Extension
 *   (Currently, this simulation outputs neuron state data in a CSV format.)
 */
#define OUTPUT_FILE_EXT ".csv"

/*
 *   Configurable data type - used to easily swap between single- and double-precision
 *   ("Simulated Floating Point Precision")
 * 
 *   To simulate using single-precision, match: 'typedef float simf_t;'
 *   To simulate using double-precision, match: 'typedef double simf_t;'
 */
typedef float simf_t;

/*
 *    Determines how long a config file and output file name can be.
 */
#define MAX_FILE_NAME 256

/*
 *   Stores simulation configuration details.
 *       - Number of timesteps to automatically run.
 */
typedef struct {

    char configFile[MAX_FILE_NAME];
    char outputFile[MAX_FILE_NAME];

    uint32_t automaticTS;

} SimConfig;

/*
 *   Stores the data related to each neuron:
 *       - Membrane Voltage,
 *
 *       - Ion Channel Gate State Variables,
 *       
 *       - Synapse State Variables,
 *       - Pre-to-post Synaptic Connections.
 */
typedef struct {

    uint32_t num_neurons;

    simf_t *mem_voltage;

    simf_t *ion_gate_states;

    simf_t *synapse_states;
    uint32_t *synapse_connectivity; // DENSE => matrix, SPARSE => dual arrays

} NeuroSoA;

/*
 *   Ion Channel Gate State Variable Mappings
 *   (Gate's index relative to start of a neuron's subarray.)
 */
#define M_NaF_INDEX 0  // Fast Sodium
#define H_NaF_INDEX 1  // Fast Sodium
#define M_NaP_INDEX 2  // Persistent Sodium
#define M_CaF_INDEX 3  // Fast Calcium
#define H_CaF_INDEX 4  // Fast Calcium
#define M_CaS_INDEX 5  // Slow Calcium
#define H_CaS_INDEX 6  // Slow Calcium
#define M_Hyp_INDEX 7  // Hyperpolarization Cation
#define M_KDe_INDEX 8  // Delayed Potassium
#define H_KDe_INDEX 9  // Delayed Potassium
#define M_KPe_INDEX 10 // Persistent Potassium
#define M_KFa_INDEX 11 // Fast Potassium
#define H_KFa_INDEX 12 // Fast Potassium
#define M_KAc_INDEX 13 // Activated Potassium (FMRFamide)

#define NUM_ION_GATES 14

/**
 *    Imports and populates simulation data from the specified
 *    configuration file.
 */
int importSimData(NeuroSoA *neuronData, SimConfig *simConfig, char *configFile) {

    // TODO: Determine temporary config file layout.
    // TODO: Write file reader for this function.
}