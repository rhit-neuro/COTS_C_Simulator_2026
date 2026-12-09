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

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
    #include <immintrin.h>
    #define CPU_PAUSE() _mm_pause()
#elif defined(__aarch64__) || defined(_M_ARM64) || defined(__arm__)
    #if defined(_MSC_VER)
        #include <intrin.h>
        #define CPU_PAUSE() __yield()
    #elif defined(__ARM_ACLE)
        #include <arm_acle.h>
        #define CPU_PAUSE() __yield()
    #else
        #define CPU_PAUSE() __asm__ __volatile__("yield" ::: "memory")
    #endif
#elif defined(__riscv)
    #define CPU_PAUSE() __asm__ __volatile__("pause" ::: "memory")
#elif defined(__powerpc__) || defined(__ppc__) || defined(__PPC__)
    #define CPU_PAUSE() __asm__ __volatile__("or 27,27,27" ::: "memory")
#else
    /* Fallback: compiler memory barrier prevents the loop from being optimized away */
    #define CPU_PAUSE() __asm__ __volatile__("" ::: "memory")
#endif


#include <math.h>
#include <stdint.h>
#include <stdlib.h>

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
 *    Ensure proper Fuse Multiply-Add execution depending on simf_t type.
 *    Performs (a * b) + c  
 */
#define SIMF_FMA(a, b, c) _Generic((a), float: fmaf, double: fma, default: fma)(a, b, c) 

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
    simf_t   dt;
    uint32_t num_neurons;
    simf_t   thresh_voltage;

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

    _Atomic uint8_t locked;

    simf_t *mem_voltage;
    

    simf_t *ion_gate_states;

    simf_t *num_synapses;           // # of synapses per neuron
    simf_t *synapse_states;         // State variables 'g' and 'h' for each synapse
    uint32_t *synapse_connectivity; // DENSE => matrix, SPARSE => dual arrays

} NeuroSoA;

/*
 *  Determines the number of live NeuroSoA structs that can be used in the
 *  simulation before needing to be rewritten by a subsequent timestep.
 */
#define NEUROSOA_BUFSZ 16

/**
 *    Imports and populates simulation data from the specified
 *    configuration file.
 */
int importSimData(NeuroSoA **neuronData, SimConfig *simConfig, char *configFile, char *outputFileName) {

    // TODO: Determine temporary config file layout.
    // TODO: Write file reader for this function.


    return 0;
}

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
 *    Computes the reciprocal of the time-constant ('Tau') function for a given ionic gate state variable.
 *    Integrates the timestep value ('dt').
 */
simf_t computeTauRec(uint16_t gate_idx) {

    // TODO: Implement this per-gate

    return 0.0;
}

/**
 *    Computes the stead-state ('f_infinity') function for a given ionic gate state variable.
 */
simf_t computeFInfin(uint16_t gate_idx) {

    // TODO: Implement this per-gate

    return 0.0;
}