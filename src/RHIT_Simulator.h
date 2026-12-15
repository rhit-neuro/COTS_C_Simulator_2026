/**
 * Rose-Hulman Institute of Technology
 * Commerical-off-the-Shelf (COTS) HNCell Model Simulator
 * 
 * Last Edited: Dec 15, 2026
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
 * 
 *   Contents:
 *      - Configuration File Name
 *      - Output File Name
 * 
 *      - Number of Timesteps to Automatically Run
 *      - Timestep Delta
 *      - Number of Neurons
 *      - Number of Maximum Synapse Connections
 *      - Threshold Voltage
 *    
 *      - Membrane Capacitance
 * 
 *      - Ion Max Conductances
 *      - Ion Reverse Potentials
 * 
 *      - Synapse Max Conductances
 *      - Synapse Reverse Potentials
 *      - Normalization Factor  
 */
typedef struct {

    char configFile[MAX_FILE_NAME];
    char outputFile[MAX_FILE_NAME];

    uint32_t automaticTS;       // Number of Timesteps to Automatically Run
    simf_t   dt;                // Timestep Delta
    uint32_t num_neurons;       // Number of Neurons
    uint32_t max_connections;   // Number of Maximum Synapse Connections
    simf_t   thresh_voltage;    // Threshold Voltage

    simf_t   *mem_cap;          // Membrance Capacitances

    simf_t   *ion_max_cond;     // Ion Max Conductances
    simf_t   *ion_rev_pot;      // Ion Reverse Potentials

    simf_t   *syn_max_cond;     // Synapse Max Conductances
    simf_t   *syn_rev_pot;      // Synapse Reverse Potentials
    simf_t   norm_factor;       // Normalization Factor

} SimConfig;

/*
 *   Stores the DYNAMIC data related to each neuron.
 *   (i.e., what changes each timestep, what is recorded to an output file)
 * 
 *   Contents:
 *       - Membrane Voltage
 *
 *       - Ion Channel Gate State Variables ('m' and 'h')
 *       
 *       - Number of Synapses Connections 
 *       - Synapse State Variables ('g' and 'h')
 *       - Pre-to-post Synaptic Connections (DENSE => Matrix, SPARSE => Dual Arrays)
 */
typedef struct {

    _Atomic uint8_t locked;

    simf_t *mem_voltage;            // Membrane Voltages
    
    simf_t *ion_gate_states;        // Ion Channel Gate State Variables ('m' and 'h')

    simf_t *num_synapses;           // Number of Synapses Connections 
    simf_t *synapse_states;         // Synapse State Variables ('g' and 'h')
    uint16_t *AP;                   // Action Potential ("Spike") Vector
    uint32_t *synapse_connectivity; // Pre-to-post Synaptic Connections (DENSE => Matrix, SPARSE => Dual Arrays)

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
int importSimData(NeuroSoA **neuronData, SimConfig **simConfig, char *configFile, char *outputFileName) {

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
#define M_CaF_INDEX 2  // Fast Calcium
#define H_CaF_INDEX 3  // Fast Calcium
#define M_CaS_INDEX 4  // Slow Calcium
#define H_CaS_INDEX 5  // Slow Calcium
#define M_KDe_INDEX 6  // Delayed Potassium
#define H_KDe_INDEX 7  // Delayed Potassium
#define M_KFa_INDEX 8  // Fast Potassium
#define H_KFa_INDEX 9  // Fast Potassium

#define M_NaP_INDEX 10 // Persistent Sodium
#define M_Hyp_INDEX 11 // Hyperpolarization Cation
#define M_KPe_INDEX 12 // Persistent Potassium
#define M_KAc_INDEX 13 // Activated Potassium (FMRFamide)

#define NUM_ION_GATES 14

/*
 *   Ion Channel Current Mappings
 *   (Current's index relative to start of a neuron's subarray.)
 */

// These currents have both 'm' and 'h' gates
#define FAST_SODIUM_INDEX  0    // Fast Soidum Current
#define FAST_CALCIUM_INDEX 1    // Fast Calcium Current
#define SLOW_CALCIUM_INDEX 2    // Slow Calcium Current
#define DELY_POTASS_INDEX  3    // Delayed Potassium Current
#define FAST_POTASS_INDEX  4    // Fast Potassium Current

// These currents only have an 'm' gate.
#define PERS_SODIUM_INDEX  5    // Persistent Sodium Current
#define HYPR_CATION_INDEX  6    // Hyperpolarization Cation Current
#define PERS_POTASS_INDEX  7    // Persistent Potassium Current
#define ACTV_POTASS_INDEX  8    // Activated Potassium (FMRFamide) Current
#define LEAK_CURRENT_INDEX 9    // Leak Current - technically a synapse current, but placed here to balance workload

#define NUM_DUAL_GATE_CUR   5                       // Number of Ion Currents with both 'm' and 'h' Gates
#define LAST_DUAL_GATE_CUR  (NUM_DUAL_GATE_CUR - 1) // Index of Last Ion Current with both 'm' and 'h' Gates
#define NUM_ION_CURRENTS   10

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