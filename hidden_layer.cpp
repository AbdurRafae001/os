/*
 * Team Member 1: Hidden Layer Process and Thread Implementation
 * 
 * Each hidden layer is a separate process.
 * Each neuron within the layer is a separate thread.
 * 
 * Weighted sum formula: neuron_output = Σ(input[i] × weight[i]) for all inputs i
 */

#include "neural_network.h"

void hiddenLayerProcess(int layer_id, int num_neurons, int num_inputs_from_prev, 
                        BidirectionalPipe& from_prev, BidirectionalPipe& to_next,
                        int num_hidden_layers) {
    (void)num_hidden_layers;
    
    stringstream ss;
    writeToOutput("");
    writeToOutput("┌─────────────────────────────────────────────────────────────┐");
    ss << "│              HIDDEN LAYER " << layer_id << " PROCESS STARTED                     │";
    writeToOutput(ss.str());
    ss.str("");
    ss << "│              (" << num_neurons << " Neurons as separate Threads)                  │";
    writeToOutput(ss.str());
    writeToOutput("└─────────────────────────────────────────────────────────────┘");
    
    // Read weights from input.txt file
    ifstream input_file("input.txt");
    if (!input_file.is_open()) {
        cerr << "Error: Cannot open input.txt" << endl;
        exit(1);
    }
    
    // Skip input values
    readValue(input_file);
    readValue(input_file);
    
    // Skip input layer weights
    int num_hidden = num_neurons;
    for (int i = 0; i < 2 * num_hidden; i++) readValue(input_file);
    
    // Skip weights of previous hidden layers
    for (int prev = 1; prev < layer_id; prev++) {
        for (int i = 0; i < num_neurons * num_neurons; i++) readValue(input_file);
    }
    
    // Read this layer's weights
    vector<vector<double>> weights = readWeights(input_file, num_neurons, num_inputs_from_prev);
    input_file.close();
    
    ss.str("");
    ss << "  [INPUT] Loaded weights from input.txt for " << num_neurons << " neurons";
    writeToOutput(ss.str());
    
    // ===== FORWARD PASS 1 =====
    writeToOutput("");
    ss.str("");
    ss << "  ╔═══════════════════════════════════════════════════════════╗";
    writeToOutput(ss.str());
    ss.str("");
    ss << "  ║         HIDDEN LAYER " << layer_id << " - FORWARD PASS 1                      ║";
    writeToOutput(ss.str());
    writeToOutput("  ╚═══════════════════════════════════════════════════════════╝");
    
    // Receive inputs from previous layer via pipe
    vector<double> inputs(num_inputs_from_prev);
    read(from_prev.forward_read, inputs.data(), sizeof(double) * num_inputs_from_prev);
    
    ss.str("");
    ss << "  [IPC] Received " << num_inputs_from_prev << " inputs via pipe from previous layer";
    writeToOutput(ss.str());
    
    // Shared output vector protected by mutex
    vector<double> outputs(num_neurons, 0.0);
    mutex output_mutex;
    
    // Neuron thread function - computes weighted sum
    auto neuronThread = [&](int neuron_id, const vector<double>& neuron_weights) {
        double sum = 0.0;
        for (size_t i = 0; i < inputs.size(); i++) {
            sum += inputs[i] * neuron_weights[i];
        }
        
        lock_guard<mutex> lock(output_mutex);
        outputs[neuron_id] = sum;
        
        stringstream msg;
        msg << "    [THREAD " << neuron_id << "] Neuron " << neuron_id 
            << ": weighted_sum = " << fixed << setprecision(4) << sum;
        writeToOutput(msg.str());
    };
    
    ss.str("");
    ss << "  [THREADS] Creating " << num_neurons << " neuron threads...";
    writeToOutput(ss.str());
    
    // Create threads for each neuron
    vector<thread> threads;
    for (int i = 0; i < num_neurons; i++) {
        threads.emplace_back(neuronThread, i, weights[i]);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    writeToOutput("  [THREADS] All threads joined successfully (mutex protected)");
    
    // Send outputs to next layer via pipe
    write(to_next.forward_write, outputs.data(), sizeof(double) * num_neurons);
    
    ss.str("");
    ss << "  [IPC] Sent " << num_neurons << " outputs via pipe to next layer";
    writeToOutput(ss.str());
    
    // ===== BACKWARD PASS =====
    writeToOutput("");
    ss.str("");
    ss << "  ╔═══════════════════════════════════════════════════════════╗";
    writeToOutput(ss.str());
    ss.str("");
    ss << "  ║         HIDDEN LAYER " << layer_id << " - BACKWARD PASS                       ║";
    writeToOutput(ss.str());
    writeToOutput("  ╚═══════════════════════════════════════════════════════════╝");
    
    // Receive backward signals from next layer
    vector<double> backward_inputs(2);
    read(to_next.backward_read, backward_inputs.data(), sizeof(double) * 2);
    
    writeToOutput("  [IPC] Received backward signals via pipe:");
    writeToOutput("    • f(x1) = " + to_string(backward_inputs[0]));
    writeToOutput("    • f(x2) = " + to_string(backward_inputs[1]));
    
    // Forward backward signals to previous layer
    write(from_prev.backward_write, backward_inputs.data(), sizeof(double) * 2);
    writeToOutput("  [IPC] Forwarded backward signals to previous layer");
    
    // ===== FORWARD PASS 2 =====
    writeToOutput("");
    ss.str("");
    ss << "  ╔═══════════════════════════════════════════════════════════╗";
    writeToOutput(ss.str());
    ss.str("");
    ss << "  ║         HIDDEN LAYER " << layer_id << " - FORWARD PASS 2                      ║";
    writeToOutput(ss.str());
    writeToOutput("  ╚═══════════════════════════════════════════════════════════╝");
    
    // Receive new inputs
    read(from_prev.forward_read, inputs.data(), sizeof(double) * num_inputs_from_prev);
    
    ss.str("");
    ss << "  [IPC] Received " << num_inputs_from_prev << " new inputs via pipe";
    writeToOutput(ss.str());
    
    // Reset outputs
    fill(outputs.begin(), outputs.end(), 0.0);
    
    ss.str("");
    ss << "  [THREADS] Creating " << num_neurons << " neuron threads for pass 2...";
    writeToOutput(ss.str());
    
    threads.clear();
    for (int i = 0; i < num_neurons; i++) {
        threads.emplace_back(neuronThread, i, weights[i]);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    writeToOutput("  [THREADS] All threads joined successfully");
    
    // Send outputs to next layer
    write(to_next.forward_write, outputs.data(), sizeof(double) * num_neurons);
    
    ss.str("");
    ss << "  [IPC] Sent " << num_neurons << " outputs via pipe to next layer";
    writeToOutput(ss.str());
    
    // Close all pipes
    close(from_prev.forward_read);
    close(from_prev.backward_write);
    close(to_next.forward_write);
    close(to_next.backward_read);
    writeToOutput("  [CLEANUP] Closed all pipes");
    
    exit(0);
}
