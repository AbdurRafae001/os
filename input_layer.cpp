/*
 * Team Member 1: Input Layer Process and Thread Implementation
 * 
 * Input layer has exactly 2 neurons (as per specification).
 * Each neuron is a separate thread that computes weighted contributions.
 * 
 * Weighted sum formula: output[h] = Σ(input[i] × weight[i][h]) for all input neurons i
 */

#include "neural_network.h"

void inputLayerProcess(int num_hidden_neurons, BidirectionalPipe& pipe_to_hidden) {
    writeToOutput("");
    writeToOutput("┌─────────────────────────────────────────────────────────────┐");
    writeToOutput("│              INPUT LAYER PROCESS STARTED                     │");
    writeToOutput("│              (2 Neurons as separate Threads)                 │");
    writeToOutput("└─────────────────────────────────────────────────────────────┘");
    
    // Read inputs and weights from input.txt file
    ifstream input_file("input.txt");
    if (!input_file.is_open()) {
        cerr << "Error: Cannot open input.txt" << endl;
        exit(1);
    }
    
    // Read 2 input values for 2 input neurons
    vector<double> inputs(2);
    inputs[0] = readValue(input_file);
    inputs[1] = readValue(input_file);
    
    writeToOutput("");
    writeToOutput("  [INPUT] Reading from input.txt:");
    writeToOutput("    • Input Neuron 0: " + to_string(inputs[0]));
    writeToOutput("    • Input Neuron 1: " + to_string(inputs[1]));
    
    // Read weights for each input neuron to each hidden neuron
    vector<vector<double>> weights(2);
    weights[0].resize(num_hidden_neurons);
    weights[1].resize(num_hidden_neurons);
    
    for (int i = 0; i < num_hidden_neurons; i++) {
        weights[0][i] = readValue(input_file);
    }
    for (int i = 0; i < num_hidden_neurons; i++) {
        weights[1][i] = readValue(input_file);
    }
    input_file.close();
    
    writeToOutput("    • Loaded weights for " + to_string(num_hidden_neurons) + " hidden neurons");
    
    // ===== FORWARD PASS 1 =====
    writeToOutput("");
    writeToOutput("  ╔═══════════════════════════════════════════════════════════╗");
    writeToOutput("  ║            INPUT LAYER - FORWARD PASS 1                   ║");
    writeToOutput("  ╚═══════════════════════════════════════════════════════════╝");
    
    // Shared output vector protected by mutex
    vector<double> outputs(num_hidden_neurons, 0.0);
    mutex output_mutex;
    
    // Neuron thread function - computes weighted contributions
    // Formula: output[h] += input[neuron_id] × weight[neuron_id][h]
    auto neuronThread = [&](int neuron_id, const vector<double>& neuron_weights) {
        lock_guard<mutex> lock(output_mutex);
        for (int h = 0; h < num_hidden_neurons; h++) {
            outputs[h] += inputs[neuron_id] * neuron_weights[h];
        }
        
        stringstream ss;
        ss << "    [THREAD " << neuron_id << "] Neuron " << neuron_id 
           << ": Computed weighted contributions using mutex";
        writeToOutput(ss.str());
    };
    
    writeToOutput("  [THREADS] Creating 2 neuron threads...");
    
    // Create threads for each neuron (2 neurons = 2 threads)
    vector<thread> threads;
    for (int i = 0; i < 2; i++) {
        threads.emplace_back(neuronThread, i, weights[i]);
    }
    
    // Wait for all threads to complete
    for (auto& t : threads) {
        t.join();
    }
    
    writeToOutput("  [THREADS] All threads joined successfully");
    
    // Send aggregated outputs to hidden layer via pipe (IPC)
    write(pipe_to_hidden.forward_write, outputs.data(), sizeof(double) * num_hidden_neurons);
    
    writeToOutput("");
    writeToOutput("  [IPC] Sent " + to_string(num_hidden_neurons) + " aggregated outputs via pipe to Hidden Layer 1");
    
    // ===== BACKWARD PASS =====
    writeToOutput("");
    writeToOutput("  ╔═══════════════════════════════════════════════════════════╗");
    writeToOutput("  ║            INPUT LAYER - BACKWARD PASS                    ║");
    writeToOutput("  ╚═══════════════════════════════════════════════════════════╝");
    
    // Receive backward signals f(x1) and f(x2) from output layer via pipe
    vector<double> backward_signals(2);
    read(pipe_to_hidden.backward_read, backward_signals.data(), sizeof(double) * 2);
    
    writeToOutput("  [IPC] Received backward signals via pipe:");
    writeToOutput("    • f(x1) = " + to_string(backward_signals[0]));
    writeToOutput("    • f(x2) = " + to_string(backward_signals[1]));
    
    // ===== FORWARD PASS 2 =====
    writeToOutput("");
    writeToOutput("  ╔═══════════════════════════════════════════════════════════╗");
    writeToOutput("  ║            INPUT LAYER - FORWARD PASS 2                   ║");
    writeToOutput("  ║       (Using backward signals as new inputs)              ║");
    writeToOutput("  ╚═══════════════════════════════════════════════════════════╝");
    
    inputs[0] = backward_signals[0];  // f(x1) becomes new input[0]
    inputs[1] = backward_signals[1];  // f(x2) becomes new input[1]
    
    writeToOutput("  [INPUT] New inputs for Forward Pass 2:");
    writeToOutput("    • Input Neuron 0: " + to_string(inputs[0]) + " (from f(x1))");
    writeToOutput("    • Input Neuron 1: " + to_string(inputs[1]) + " (from f(x2))");
    
    // Reset outputs for second pass
    fill(outputs.begin(), outputs.end(), 0.0);
    
    writeToOutput("  [THREADS] Creating 2 neuron threads for pass 2...");
    
    // Create new threads for second forward pass
    threads.clear();
    for (int i = 0; i < 2; i++) {
        threads.emplace_back(neuronThread, i, weights[i]);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    writeToOutput("  [THREADS] All threads joined successfully");
    
    // Send second pass outputs via pipe
    write(pipe_to_hidden.forward_write, outputs.data(), sizeof(double) * num_hidden_neurons);
    
    writeToOutput("  [IPC] Sent " + to_string(num_hidden_neurons) + " outputs via pipe to Hidden Layer 1");
    
    // Close pipes after use
    close(pipe_to_hidden.forward_write);
    close(pipe_to_hidden.backward_read);
    writeToOutput("  [CLEANUP] Closed pipes");
    
    exit(0);
}
