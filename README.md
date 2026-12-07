# COTS_C_Simulator_2026
A low-level program that simulates HNCell model action potential propagation; built for generic, commericial-off-the-shelf laptops instead of high-performance computing clusters.

## Compiling the Simulator
Compilation of the simulator must be done before it can be executed and run. To compile the simulator, follow the steps provided:
1. Open a Terminal window.
2. Within the Terminal, navigate to this folder ("`\COTS_C_Simulator_2026`").
  3. Run the following commands in the order given:
 - `make clean` (Removes older compilations of the simulator, providing a clean slate.)
 - `make all` (Compiles simulator code and creates an executable file in `bin` folder)
 4. Run `./bin/RHIT_Simulator <config_file.extension> <output_file_name`