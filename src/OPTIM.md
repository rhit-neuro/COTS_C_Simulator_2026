# Simulation Optimizations

## Compiler Flags (CFLAGS)

**-Wall**: Enables Warnings.

**-fopenmp**: Enable handling of OpenMP directives and generate parallel code. 

**-march=native**: Allows use of instructions that require the listed architecture. (Used for SIMD instructions, like AVX or NEON.)

## Linker Flags (LDFLAGS)

**-fopenmp**: Enable handling of OpenMP directives and generate parallel code. 