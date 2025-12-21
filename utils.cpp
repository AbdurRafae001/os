/*
 * Team Member 1: File I/O and Helper Functions
 * 
 * Provides thread-safe output and file reading utilities.
 * Mutex protects shared output file from race conditions.
 */

#include "neural_network.h"

// Global mutex for thread-safe file access
mutex output_mutex;
ofstream output_file;

// Thread-safe function to write messages to both console and output.txt
// Uses flush to ensure data is written immediately (important for multi-process)
void writeToOutput(const string& message) {
    lock_guard<mutex> lock(output_mutex);
    
    // Write to console
    cout << message << endl;
    cout.flush();
    
    // Write to file (reopen in append mode for child process compatibility)
    ofstream file("output.txt", ios::app);
    if (file.is_open()) {
        file << message << endl;
        file.flush();
        file.close();
    }
}

// Read a single value from comma-separated input file
double readValue(ifstream& file) {
    double value;
    char ch;
    file >> value;
    if (file.peek() == ',') {
        file.get(ch);  // Skip comma separator
    }
    return value;
}

// Read weight matrix from file: weights[neuron][input]
vector<vector<double>> readWeights(ifstream& file, int num_neurons, int num_inputs) {
    vector<vector<double>> weights(num_neurons);
    for (int i = 0; i < num_neurons; i++) {
        weights[i].resize(num_inputs);
        for (int j = 0; j < num_inputs; j++) {
            weights[i][j] = readValue(file);
        }
    }
    return weights;
}
