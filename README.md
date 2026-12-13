# APB4 SystemC Peripheral Interconnect

A C++ / SystemC educational simulation of an APB-style peripheral bus system, featuring a master transaction controller, address-decoded interconnect, and two memory-mapped slave models.

## Project Overview

The simulation models a basic peripheral access path:

```text
                 +------------------+
                 |   APB Master     |
                 | IDLE / SETUP /   |
                 | ACCESS control   |
                 +--------+---------+
                          |
                    APB-style bus
                          |
                 +--------v---------+
                 |  Interconnect    |
                 | Address decoder  |
                 +----+--------+----+
                      |        |
              +-------v--+  +--v--------+
              | Slave 0  |  | Slave 1   |
              | 256 x 32|  | 256 x 32  |
              | registers| | registers |
              +----------+  +-----------+
```

## Features

- SystemC modules for master, interconnect, and slaves
- Master states: `IDLE`, `SETUP`, and `ACCESS`
- Two address-mapped slave regions:
  - Slave 0: `0x0000–0x03FF`
  - Slave 1: `0x1000–0x13FF`
- 256 × 32-bit register array in each slave model
- Read and write transaction stimulus in `main.cpp`
- Four-bit byte write strobe (`PSTRB`)
- Two-cycle wait-state counter in the slave model
- Error response modeling for misaligned and unmapped accesses
- VCD waveform generation for GTKWave

## Repository Contents

```text
APB4_Project/
└── src/
    ├── apb_master.h
    ├── apb_interconnect.h
    ├── apb_slave.h
    ├── apb_types.h
    └── main.cpp
```

The uploaded archive also contains prebuilt simulation executables, a VCD file, and backup files. For a clean public repository, commit source files and useful waveform/result artifacts; avoid committing compiled binaries or `.save` backups.

## Requirements

- Linux or WSL
- C++ compiler
- SystemC 2.3.x library and headers
- GTKWave (optional, for viewing VCD traces)

The original project was developed with SystemC 2.3.4 and a C++14 build configuration.

## Build

From the project root, compile the source:

```bash
g++ -std=c++14 -Wall \
    -I${SYSTEMC_HOME}/include \
    src/main.cpp \
    -L${SYSTEMC_HOME}/lib-linux64 \
    -lsystemc -lm \
    -o apb_sim
```

Adjust the library path (`-L...`) to match your SystemC installation. Some installations may place the library under `/opt/systemc/lib` or another directory.

## Run

```bash
./apb_sim
```

The simulation creates a VCD waveform file named `apb_wave.vcd` in the current working directory and prints transaction activity to the terminal.

## View Waveforms

```bash
gtkwave apb_wave.vcd
```

Signals traced include clock, `PSEL`, `PENABLE`, address and data, `PWRITE`, `PSTRB`, `PREADY`, `PRDATA`, `PSLVERR`, slave selects, and custom transaction/phase markers.

## Design Notes

This repository is a learning and simulation project that demonstrates the structure of a peripheral bus master, address decoding, slave response logic, register storage, and waveform-based observation.

**Scope note:** This is a simplified APB-style SystemC model, not a complete or protocol-certified APB4 implementation. Review and extend the design and testbench before using it as a compliance or production reference.

## Future Improvements

- Add a dedicated self-checking testbench and assertions
- Verify reads, writes, byte strobes, wait states, and invalid addresses systematically
- Improve transaction sequencing and completion handling
- Add a clean Makefile and configurable build paths
- Document test results with waveform screenshots
- Refine protocol behavior against the AMBA APB specification

## Author

**Gourav Verma**  
M.Tech Electronics Design & Technology  
[GitHub](https://github.com/GouravVe) • [LinkedIn](https://www.linkedin.com/in/gourav-verma-778036270/)
