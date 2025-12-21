/*
 * Team Member 2: Main Process, IPC Setup, and Process Management
 * 
 * This file handles:
 * - User input for network configuration (dynamic layer/neuron count)
 * - Named pipe (FIFO) creation using mkfifo()
 * - Process creation using fork() for each layer
 * - Process synchronization using waitpid()
 * - Resource cleanup: close() for file descriptors, unlink() for FIFOs
 */

#include "neural_network.h"
#include <iomanip>

int main() {
    // Clear output file at start
    ofstream clearFile("output.txt", ios::trunc);
    clearFile.close();
    
    writeToOutput("╔═════════════════════════════════════════════════════════════════╗");
    writeToOutput("║                                                                 ║");
    writeToOutput("║     MULTI-CORE NEURAL NETWORK SIMULATION USING                  ║");
    writeToOutput("║              PROCESSES AND THREADS                              ║");
    writeToOutput("║                                                                 ║");
    writeToOutput("║  Architecture: Layer = Process (fork)                           ║");
    writeToOutput("║                Neuron = Thread (pthread)                        ║");
    writeToOutput("║  IPC: Named Pipes (FIFOs) with mkfifo()                         ║");
    writeToOutput("║  Sync: Mutex for thread-safe access                             ║");
    writeToOutput("║                                                                 ║");
    writeToOutput("╚═════════════════════════════════════════════════════════════════╝");
    writeToOutput("");
    
    // Dynamic configuration from user input
    int num_hidden_layers, num_neurons;
    cout << "Enter number of hidden layers: ";
    cin >> num_hidden_layers;
    cout << "Enter number of neurons in each hidden/output layer: ";
    cin >> num_neurons;
    
    writeToOutput("┌─────────────────────────────────────────────────────────────────┐");
    writeToOutput("│                    NETWORK CONFIGURATION                        │");
    writeToOutput("├─────────────────────────────────────────────────────────────────┤");
    writeToOutput("│  Input Layer:    2 neurons (fixed as per specification)         │");
    writeToOutput("│  Hidden Layers:  " + to_string(num_hidden_layers) + " layer(s) with " + to_string(num_neurons) + " neurons each                  │");
    writeToOutput("│  Output Layer:   " + to_string(num_neurons) + " neurons                                        │");
    writeToOutput("├─────────────────────────────────────────────────────────────────┤");
    writeToOutput("│  Total Processes: " + to_string(num_hidden_layers + 2) + " (1 Input + " + to_string(num_hidden_layers) + " Hidden + 1 Output)             │");
    writeToOutput("│  Total Threads:   " + to_string(2 + num_hidden_layers * num_neurons + num_neurons) + " neurons as threads                          │");
    writeToOutput("└─────────────────────────────────────────────────────────────────┘");
    
    // Create named pipes (FIFOs)
    writeToOutput("");
    writeToOutput("┌─────────────────────────────────────────────────────────────────┐");
    writeToOutput("│                    IPC SETUP - NAMED PIPES                      │");
    writeToOutput("└─────────────────────────────────────────────────────────────────┘");
    
    vector<BidirectionalPipe> pipes(num_hidden_layers + 1);
    
    for (int i = 0; i <= num_hidden_layers; i++) {
        pipes[i].forward_read_name = "/tmp/nn_forward_" + to_string(i);
        pipes[i].forward_write_name = "/tmp/nn_forward_" + to_string(i);
        pipes[i].backward_read_name = "/tmp/nn_backward_" + to_string(i);
        pipes[i].backward_write_name = "/tmp/nn_backward_" + to_string(i);
        
        // Remove existing FIFOs
        unlink(pipes[i].forward_read_name.c_str());
        unlink(pipes[i].backward_read_name.c_str());
        
        // Create new FIFOs using mkfifo()
        if (mkfifo(pipes[i].forward_read_name.c_str(), 0666) == -1) {
            perror("mkfifo forward");
            exit(1);
        }
        if (mkfifo(pipes[i].backward_read_name.c_str(), 0666) == -1) {
            perror("mkfifo backward");
            exit(1);
        }
        
        writeToOutput("  [FIFO] Created: " + pipes[i].forward_read_name + " (forward)");
        writeToOutput("  [FIFO] Created: " + pipes[i].backward_read_name + " (backward)");
    }
    
    writeToOutput("");
    writeToOutput("╔═════════════════════════════════════════════════════════════════╗");
    writeToOutput("║                                                                 ║");
    writeToOutput("║                    FORWARD PASS 1                               ║");
    writeToOutput("║              (Input → Hidden → Output)                          ║");
    writeToOutput("║                                                                 ║");
    writeToOutput("╚═════════════════════════════════════════════════════════════════╝");
    
    // Create Input Layer Process
    writeToOutput("");
    writeToOutput("[PROCESS] Creating Input Layer process using fork()...");
    
    pid_t input_pid = fork();
    if (input_pid == 0) {
        usleep(100000);
        pipes[0].forward_write = open(pipes[0].forward_write_name.c_str(), O_WRONLY);
        if (pipes[0].forward_write == -1) {
            perror("open FIFO forward_write in input layer");
            exit(1);
        }
        pipes[0].backward_read = open(pipes[0].backward_read_name.c_str(), O_RDONLY);
        if (pipes[0].backward_read == -1) {
            perror("open FIFO backward_read in input layer");
            exit(1);
        }
        inputLayerProcess(num_neurons, pipes[0]);
        close(pipes[0].forward_write);
        close(pipes[0].backward_read);
        exit(0);
    }
    
    // Create Hidden Layer Processes
    vector<pid_t> hidden_pids(num_hidden_layers);
    for (int i = 0; i < num_hidden_layers; i++) {
        writeToOutput("[PROCESS] Creating Hidden Layer " + to_string(i+1) + " process using fork()...");
        
        hidden_pids[i] = fork();
        if (hidden_pids[i] == 0) {
            usleep(100000);
            pipes[i].forward_read = open(pipes[i].forward_read_name.c_str(), O_RDONLY);
            if (pipes[i].forward_read == -1) {
                perror("open FIFO forward_read in hidden layer");
                exit(1);
            }
            pipes[i].backward_write = open(pipes[i].backward_write_name.c_str(), O_WRONLY);
            if (pipes[i].backward_write == -1) {
                perror("open FIFO backward_write in hidden layer");
                exit(1);
            }
            pipes[i+1].forward_write = open(pipes[i+1].forward_write_name.c_str(), O_WRONLY);
            if (pipes[i+1].forward_write == -1) {
                perror("open FIFO forward_write (next) in hidden layer");
                exit(1);
            }
            pipes[i+1].backward_read = open(pipes[i+1].backward_read_name.c_str(), O_RDONLY);
            if (pipes[i+1].backward_read == -1) {
                perror("open FIFO backward_read (next) in hidden layer");
                exit(1);
            }
            int num_inputs = num_neurons;
            hiddenLayerProcess(i + 1, num_neurons, num_inputs, 
                             pipes[i], pipes[i+1], num_hidden_layers);
            close(pipes[i].forward_read);
            close(pipes[i].backward_write);
            close(pipes[i+1].forward_write);
            close(pipes[i+1].backward_read);
            exit(0);
        }
    }
    
    // Create Output Layer Process
    writeToOutput("[PROCESS] Creating Output Layer process using fork()...");
    
    pid_t output_pid = fork();
    if (output_pid == 0) {
        usleep(100000);
        pipes[num_hidden_layers].forward_read = open(pipes[num_hidden_layers].forward_read_name.c_str(), O_RDONLY);
        if (pipes[num_hidden_layers].forward_read == -1) {
            perror("open FIFO forward_read in output layer");
            exit(1);
        }
        pipes[num_hidden_layers].backward_write = open(pipes[num_hidden_layers].backward_write_name.c_str(), O_WRONLY);
        if (pipes[num_hidden_layers].backward_write == -1) {
            perror("open FIFO backward_write in output layer");
            exit(1);
        }
        outputLayerProcess(num_neurons, num_neurons, pipes[num_hidden_layers], num_hidden_layers);
        close(pipes[num_hidden_layers].forward_read);
        close(pipes[num_hidden_layers].backward_write);
        exit(0);
    }
    
    // Wait for all processes
    waitpid(input_pid, nullptr, 0);
    for (int i = 0; i < num_hidden_layers; i++) {
        waitpid(hidden_pids[i], nullptr, 0);
    }
    waitpid(output_pid, nullptr, 0);
    
    writeToOutput("");
    writeToOutput("╔═════════════════════════════════════════════════════════════════╗");
    writeToOutput("║                                                                 ║");
    writeToOutput("║                    RESOURCE CLEANUP                             ║");
    writeToOutput("║                                                                 ║");
    writeToOutput("╚═════════════════════════════════════════════════════════════════╝");
    
    // Close file descriptors
    for (int i = 0; i <= num_hidden_layers; i++) {
        if (pipes[i].forward_read > 0) close(pipes[i].forward_read);
        if (pipes[i].forward_write > 0) close(pipes[i].forward_write);
        if (pipes[i].backward_read > 0) close(pipes[i].backward_read);
        if (pipes[i].backward_write > 0) close(pipes[i].backward_write);
    }
    writeToOutput("[CLEANUP] Closed all file descriptors");
    
    // Remove FIFOs using unlink()
    for (int i = 0; i <= num_hidden_layers; i++) {
        unlink(pipes[i].forward_read_name.c_str());
        unlink(pipes[i].backward_read_name.c_str());
        writeToOutput("[UNLINK] Removed: " + pipes[i].forward_read_name);
        writeToOutput("[UNLINK] Removed: " + pipes[i].backward_read_name);
    }
    
    writeToOutput("");
    writeToOutput("╔═════════════════════════════════════════════════════════════════╗");
    writeToOutput("║                                                                 ║");
    writeToOutput("║              SIMULATION COMPLETED SUCCESSFULLY                  ║");
    writeToOutput("║                                                                 ║");
    writeToOutput("║  ✓ All processes terminated (waitpid)                           ║");
    writeToOutput("║  ✓ All pipes closed (close)                                     ║");
    writeToOutput("║  ✓ All FIFOs removed (unlink)                                   ║");
    writeToOutput("║  ✓ Output written to output.txt                                 ║");
    writeToOutput("║                                                                 ║");
    writeToOutput("╚═════════════════════════════════════════════════════════════════╝");
    
    return 0;
}
