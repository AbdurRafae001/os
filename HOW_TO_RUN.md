# How to Run the Project on Partner's Laptop

## Quick Start Guide

### Prerequisites
- Linux/Ubuntu operating system
- GCC compiler (g++) with C++11 support
- Make utility
- Terminal/Command line access

---

## Step-by-Step Instructions

### Step 1: Transfer the Project Files

**Option A: USB Drive**
1. Copy the entire project folder to a USB drive
2. Insert USB into partner's laptop
3. Copy project folder to desktop or any location

**Option B: Cloud Storage (Google Drive, Dropbox, etc.)**
1. Upload project folder to cloud storage
2. Download on partner's laptop
3. Extract if zipped

**Option C: Network Transfer**
1. Share folder over network
2. Copy to partner's laptop

### Step 2: Open Terminal

1. Open Terminal application (Ctrl+Alt+T on Ubuntu)
2. Navigate to project directory:
   ```bash
   cd ~/Desktop/project
   ```
   (Adjust path based on where you saved the project)

### Step 3: Verify Files

Check that all required files are present:
```bash
ls -l *.cpp *.h Makefile input.txt
```

You should see:
- `main.cpp`
- `input_layer.cpp`
- `hidden_layer.cpp`
- `output_layer.cpp`
- `utils.cpp`
- `neural_network.h`
- `Makefile`
- `input.txt`

### Step 4: Compile the Project

```bash
# Clean any previous builds
make clean

# Compile the project
make
```

**Expected Output:**
```
g++ -std=c++11 -pthread -Wall -Wextra -c main.cpp -o main.o
g++ -std=c++11 -pthread -Wall -Wextra -c utils.cpp -o utils.o
g++ -std=c++11 -pthread -Wall -Wextra -c input_layer.cpp -o input_layer.o
g++ -std=c++11 -pthread -Wall -Wextra -c hidden_layer.cpp -o hidden_layer.o
g++ -std=c++11 -pthread -Wall -Wextra -c output_layer.cpp -o output_layer.o
g++ -std=c++11 -pthread -Wall -Wextra -o neural_network main.o utils.o input_layer.o hidden_layer.o output_layer.o
```

If compilation succeeds, you'll see an executable file `neural_network`.

### Step 5: Run the Program

```bash
./neural_network
```

### Step 6: Enter Configuration

The program will prompt you for input:

```
Enter number of hidden layers: 2
Enter number of neurons in each hidden/output layer: 8
```

**Example Input:**
- Hidden layers: `2`
- Neurons per layer: `8`

Press Enter after each input.

### Step 7: View Output

After the program completes, view the output:

```bash
cat output.txt
```

Or open `output.txt` in any text editor:
```bash
gedit output.txt
# or
nano output.txt
```

---

## Complete Example Session

```bash
# Navigate to project directory
cd ~/Desktop/project

# Compile
make clean
make

# Run program
./neural_network

# When prompted, enter:
# Number of hidden layers: 2
# Number of neurons: 8

# View output
cat output.txt
```

---

## Troubleshooting

### Problem: "make: command not found"

**Solution:**
```bash
# Install make (Ubuntu/Debian)
sudo apt-get update
sudo apt-get install make
```

### Problem: "g++: command not found"

**Solution:**
```bash
# Install GCC compiler (Ubuntu/Debian)
sudo apt-get update
sudo apt-get install g++
```

### Problem: Compilation Errors

**Check GCC version:**
```bash
g++ --version
```

Should be GCC 4.8 or higher for C++11 support.

**If version is too old:**
```bash
sudo apt-get update
sudo apt-get install g++-4.8
```

### Problem: "Permission denied" when running

**Solution:**
```bash
chmod +x neural_network
./neural_network
```

### Problem: "Cannot open input.txt"

**Solution:**
Make sure `input.txt` is in the same directory:
```bash
ls -l input.txt
```

If missing, check the project folder or ask for the file.

### Problem: "File exists" error for FIFOs

**Solution:**
Clean up leftover FIFOs:
```bash
rm -f /tmp/nn_forward_* /tmp/nn_backward_*
```

Then run the program again.

### Problem: Program hangs or doesn't complete

**Solution:**
1. Check if `input.txt` has correct format
2. Make sure you entered valid numbers (positive integers)
3. Press Ctrl+C to stop, then check for errors

---

## What to Expect

### Successful Run Output

The program will:
1. Display network configuration
2. Show process creation messages
3. Display forward pass outputs
4. Compute f(x1) and f(x2)
5. Show backward pass outputs
6. Perform second forward pass
7. Display cleanup messages
8. Show "SIMULATION COMPLETED SUCCESSFULLY"

### Output File

All output is saved to `output.txt` with:
- Network configuration
- Process and thread creation logs
- Forward/backward pass results
- f(x1) and f(x2) computations
- Resource cleanup messages

---

## System Requirements

- **Operating System:** Linux/Ubuntu (recommended)
- **Compiler:** GCC 4.8+ with C++11 support
- **Memory:** Sufficient for dynamic process/thread creation
- **Disk Space:** Minimal (few MB)

---

## Quick Reference Commands

```bash
# Navigate to project
cd /path/to/project

# Compile
make clean && make

# Run
./neural_network

# View output
cat output.txt

# Clean up (if needed)
rm -f /tmp/nn_forward_* /tmp/nn_backward_*
```

---

## Need Help?

If you encounter any issues:
1. Check this guide's troubleshooting section
2. Verify all files are present
3. Check GCC and Make are installed
4. Contact team members for assistance

---

**Good luck with your demo! 🚀**

