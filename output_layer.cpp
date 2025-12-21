/*
 * Team Member 2: Output Layer Process, Backward Pass, and f(x1)/f(x2) Computation
 * 
 * Output layer computes weighted sums for each neuron, then:
 * - Aggregates all outputs into total_sum (x)
 * - Computes f(x1) = (x² + x + 1) / 2
 * - Computes f(x2) = (x² - x) / 2
 * - Sends f(x1) and f(x2) backward through the network
 */

#include "neural_network.h"

void outputLayerProcess(int num_neurons, int num_inputs, BidirectionalPipe& from_hidden,
                       int num_hidden_layers) {
    stringstream ss;
    writeToOutput("");
    writeToOutput("┌─────────────────────────────────────────────────────────────┐");
    writeToOutput("│              OUTPUT LAYER PROCESS STARTED                    │");
    ss << "│              (" << num_neurons << " Neurons as separate Threads)                  │";
    writeToOutput(ss.str());
    writeToOutput("└─────────────────────────────────────────────────────────────┘");
    
    // Read weights from input.txt
    ifstream input_file("input.txt");
    if (!input_file.is_open()) {
        cerr << "Error: Cannot open input.txt" << endl;
        exit(1);
    }
    
    // Skip input values
    readValue(input_file);
    readValue(input_file);
    
    // Skip input layer weights
    for (int i = 0; i < 2 * num_neurons; i++) readValue(input_file);
    
    // Skip all hidden layer weights
    for (int h = 0; h < num_hidden_layers; h++) {
        for (int i = 0; i < num_neurons * num_neurons; i++) readValue(input_file);
    }
    
    // Read output layer weights
    vector<vector<double>> weights = readWeights(input_file, num_neurons, num_inputs);
    input_file.close();
    
    ss.str("");
    ss << "  [INPUT] Loaded weights from input.txt for " << num_neurons << " neurons";
    writeToOutput(ss.str());
    
    // ===== FORWARD PASS 1 =====
    writeToOutput("");
    writeToOutput("  ╔═══════════════════════════════════════════════════════════╗");
    writeToOutput("  ║            OUTPUT LAYER - FORWARD PASS 1                  ║");
    writeToOutput("  ╚═══════════════════════════════════════════════════════════╝");
    
    // Receive inputs from last hidden layer via pipe
    vector<double> inputs(num_inputs);
    read(from_hidden.forward_read, inputs.data(), sizeof(double) * num_inputs);
    
    ss.str("");
    ss << "  [IPC] Received " << num_inputs << " inputs via pipe from Hidden Layer " << num_hidden_layers;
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
    
    // Aggregate all neuron outputs
    double total_sum = 0.0;
    for (double val : outputs) {
        total_sum += val;
    }
    
    writeToOutput("");
    writeToOutput("  ┌───────────────────────────────────────────────────────────┐");
    writeToOutput("  │                  AGGREGATION RESULT                       │");
    writeToOutput("  └───────────────────────────────────────────────────────────┘");
    ss.str("");
    ss << "    Total Sum (x) = " << fixed << setprecision(6) << total_sum;
    writeToOutput(ss.str());
    
    // Compute f(x1) and f(x2)
    double x = total_sum;
    double f_x1 = (x * x + x + 1.0) / 2.0;
    double f_x2 = (x * x - x) / 2.0;
    
    writeToOutput("");
    writeToOutput("  ┌───────────────────────────────────────────────────────────┐");
    writeToOutput("  │              f(x1) AND f(x2) COMPUTATION                  │");
    writeToOutput("  │                                                           │");
    writeToOutput("  │    Formula: f(x1) = (x² + x + 1) / 2                     │");
    writeToOutput("  │    Formula: f(x2) = (x² - x) / 2                         │");
    writeToOutput("  └───────────────────────────────────────────────────────────┘");
    ss.str("");
    ss << "    f(x1) = (" << x << "² + " << x << " + 1) / 2 = " << f_x1;
    writeToOutput(ss.str());
    ss.str("");
    ss << "    f(x2) = (" << x << "² - " << x << ") / 2 = " << f_x2;
    writeToOutput(ss.str());
    
    // ===== BACKWARD PASS =====
    writeToOutput("");
    writeToOutput("  ╔═══════════════════════════════════════════════════════════╗");
    writeToOutput("  ║            OUTPUT LAYER - BACKWARD PASS                   ║");
    writeToOutput("  ║        (Sending f(x1) and f(x2) to previous layers)       ║");
    writeToOutput("  ╚═══════════════════════════════════════════════════════════╝");
    
    // Send backward signals via pipe
    vector<double> backward_signals(2);
    backward_signals[0] = f_x1;
    backward_signals[1] = f_x2;
    
    write(from_hidden.backward_write, backward_signals.data(), sizeof(double) * 2);
    
    writeToOutput("  [IPC] Sent backward signals via pipe:");
    ss.str("");
    ss << "    • f(x1) = " << f_x1;
    writeToOutput(ss.str());
    ss.str("");
    ss << "    • f(x2) = " << f_x2;
    writeToOutput(ss.str());
    
    // ===== FORWARD PASS 2 =====
    writeToOutput("");
    writeToOutput("  ╔═══════════════════════════════════════════════════════════╗");
    writeToOutput("  ║            OUTPUT LAYER - FORWARD PASS 2                  ║");
    writeToOutput("  ║     (Using f(x1) and f(x2) propagated as new inputs)      ║");
    writeToOutput("  ╚═══════════════════════════════════════════════════════════╝");
    
    // Receive new inputs
    read(from_hidden.forward_read, inputs.data(), sizeof(double) * num_inputs);
    
    ss.str("");
    ss << "  [IPC] Received " << num_inputs << " new inputs via pipe";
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
    
    // Aggregate outputs for second pass
    total_sum = 0.0;
    for (double val : outputs) {
        total_sum += val;
    }
    
    writeToOutput("");
    writeToOutput("  ┌───────────────────────────────────────────────────────────┐");
    writeToOutput("  │              FORWARD PASS 2 - FINAL RESULT                │");
    writeToOutput("  └───────────────────────────────────────────────────────────┘");
    ss.str("");
    ss << "    Total Sum (x) = " << fixed << setprecision(6) << total_sum;
    writeToOutput(ss.str());
    
    x = total_sum;
    f_x1 = (x * x + x + 1.0) / 2.0;
    f_x2 = (x * x - x) / 2.0;
    
    ss.str("");
    ss << "    f(x1) = (x² + x + 1) / 2 = " << f_x1;
    writeToOutput(ss.str());
    ss.str("");
    ss << "    f(x2) = (x² - x) / 2 = " << f_x2;
    writeToOutput(ss.str());
    
    // Close pipes
    close(from_hidden.forward_read);
    close(from_hidden.backward_write);
    writeToOutput("  [CLEANUP] Closed all pipes");
    
    exit(0);
}
