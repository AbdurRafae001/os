/*
 * Neural Network Header File
 * 
 * Architecture: Each layer = Process (fork), Each neuron = Thread (std::thread)
 * IPC: Named pipes (FIFOs) for inter-process communication
 * Synchronization: mutex for thread-safe access to shared resources
 */

#ifndef NEURAL_NETWORK_H
#define NEURAL_NETWORK_H

#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <mutex>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <cstring>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <fcntl.h>
#include <errno.h>

using namespace std;

// Structure to hold bidirectional pipe information for IPC between layers
struct BidirectionalPipe {
    string forward_read_name;   // FIFO name for forward pass data
    string forward_write_name;
    string backward_read_name;  // FIFO name for backward pass signals
    string backward_write_name;
    int forward_read;           // File descriptors
    int forward_write;
    int backward_read;
    int backward_write;
};

// Global mutex for thread-safe file output
extern mutex output_mutex;
extern ofstream output_file;

// Utility functions for I/O
void writeToOutput(const string& message);
double readValue(ifstream& file);
vector<vector<double>> readWeights(ifstream& file, int num_neurons, int num_inputs);

// Layer process functions - each runs as a separate process
void inputLayerProcess(int num_hidden_neurons, BidirectionalPipe& pipe_to_hidden);
void hiddenLayerProcess(int layer_id, int num_neurons, int num_inputs_from_prev, 
                        BidirectionalPipe& from_prev, BidirectionalPipe& to_next,
                        int num_hidden_layers);
void outputLayerProcess(int num_neurons, int num_inputs, BidirectionalPipe& from_hidden,
                       int num_hidden_layers);

#endif
