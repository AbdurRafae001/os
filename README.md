# Multi-Core Neural Network Simulation

## CS2006: Operating Systems (Fall 2025) - Semester Project

**Team Members:**
- Abdur Rafae (22i-2638)
- Iman ZOhra (22i-2572)

**Submitted To:** Sir Asif  
**Section:** SE-B

---

## Quick Start Guide

### Prerequisites
- Linux/Ubuntu operating system
- GCC compiler with C++11 support
- Make utility
- Python 3 (optional, for frontend)

### Compilation

```bash
# Clean previous builds
make clean

# Compile the project
make
```

This will create the executable `neural_network`.

### Running the Program

```bash
./neural_network
```

The program will prompt you for:
1. Number of hidden layers
2. Number of neurons in each hidden/output layer

**Example:**
```
Enter number of hidden layers: 2
Enter number of neurons in each hidden/output layer: 8
```

### Input File

The program reads from `input.txt`. Make sure this file exists in the same directory as the executable.

**Input Format:**
- Line 1: 2 input values (comma-separated)
- Line 2-3: Weights for 2 input neurons (N weights each)
- Subsequent lines: Weights for each hidden layer (N neurons × N weights each)
- Final lines: Weights for output layer (N neurons × N weights each)

### Output

All execution logs are written to `output.txt` in the same directory.

---

## Running on Partner's Laptop

### Step 1: Transfer Files

Copy the entire project folder to your partner's laptop. Required files:
- `main.cpp`
- `input_layer.cpp`
- `hidden_layer.cpp`
- `output_layer.cpp`
- `utils.cpp`
- `neural_network.h`
- `Makefile`
- `input.txt`

### Step 2: Open Terminal

Open a terminal in the project directory.

### Step 3: Compile

```bash
make clean
make
```

### Step 4: Run

```bash
./neural_network
```

Enter the configuration when prompted.

### Step 5: View Output

```bash
cat output.txt
```

Or open `output.txt` in any text editor.

---

## Troubleshooting

### Compilation Errors

If you get compilation errors:
```bash
# Check GCC version
g++ --version

# Should be GCC 4.8+ for C++11 support
# If not, install: sudo apt-get install g++
```

### Permission Denied

If you get "Permission denied" when running:
```bash
chmod +x neural_network
./neural_network
```

### Input File Not Found

Make sure `input.txt` is in the same directory as the executable:
```bash
ls -l input.txt
```

### FIFO Errors

If you get "File exists" errors for FIFOs:
```bash
# Clean up any leftover FIFOs
rm -f /tmp/nn_forward_* /tmp/nn_backward_*
```

---

## Project Structure

```
project/
├── main.cpp              # Main process, IPC setup
├── input_layer.cpp       # Input layer implementation
├── hidden_layer.cpp      # Hidden layers implementation
├── output_layer.cpp      # Output layer implementation
├── utils.cpp             # Utility functions
├── neural_network.h      # Header file
├── Makefile              # Build automation
├── input.txt             # Input data file
└── output.txt            # Output file (generated)
```

---

## Features

- ✅ Dynamic network configuration (user input)
- ✅ Multi-process architecture (each layer = process)
- ✅ Multi-threaded neurons (each neuron = thread)
- ✅ Inter-process communication via named pipes (FIFOs)
- ✅ Thread synchronization using mutexes
- ✅ Forward and backward pass simulation
- ✅ Proper resource cleanup

---

## System Requirements

- **OS:** Linux/Ubuntu (tested on Ubuntu)
- **Compiler:** GCC 4.8+ with C++11 support
- **Libraries:** Standard C++ libraries, POSIX system calls
- **Memory:** Sufficient for dynamic process/thread creation

---

## Notes

- The program creates named pipes in `/tmp/` directory
- All pipes are automatically cleaned up after execution
- Output is written to `output.txt` in append mode (thread-safe)
- The program supports any number of hidden layers and neurons

---

*For questions or issues, refer to the project report or contact the team members.*

