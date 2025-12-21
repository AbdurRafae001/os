#!/usr/bin/env python3
"""
Helper script to generate input.txt for any network configuration
Usage: python3 generate_input.py <num_hidden_layers> <num_neurons>
Example: python3 generate_input.py 2 8
"""

import sys
import random

def generate_input_file(num_hidden_layers, num_neurons):
    """Generate input.txt file for given configuration"""
    
    # Calculate total values needed
    input_values = 2
    input_weights = 2 * num_neurons
    hidden_weights = num_hidden_layers * num_neurons * num_neurons
    output_weights = num_neurons * num_neurons
    total = input_values + input_weights + hidden_weights + output_weights
    
    print(f"Generating input.txt for:")
    print(f"  Hidden Layers: {num_hidden_layers}")
    print(f"  Neurons per Layer: {num_neurons}")
    print(f"  Total values: {total}")
    print()
    
    with open('input.txt', 'w') as f:
        # 1. Input values (2 values)
        f.write(f"{random.uniform(0.5, 2.0):.1f}, {random.uniform(0.5, 2.0):.1f}\n")
        
        # 2. Input layer weights (2 neurons × num_neurons)
        for i in range(2):
            weights = [f"{random.uniform(0.1, 1.0):.1f}" for _ in range(num_neurons)]
            f.write(", ".join(weights) + "\n")
        
        # 3. Hidden layer weights (num_hidden_layers × num_neurons × num_neurons)
        for layer in range(num_hidden_layers):
            for neuron in range(num_neurons):
                weights = [f"{random.uniform(0.1, 1.0):.1f}" for _ in range(num_neurons)]
                f.write(", ".join(weights) + "\n")
        
        # 4. Output layer weights (num_neurons × num_neurons)
        for neuron in range(num_neurons):
            weights = [f"{random.uniform(0.1, 1.0):.1f}" for _ in range(num_neurons)]
            f.write(", ".join(weights) + "\n")
    
    print(f"✅ Generated input.txt successfully!")
    print(f"   File contains {total} values")
    print(f"   Format: 2 inputs + {input_weights} input weights + {hidden_weights} hidden weights + {output_weights} output weights")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python3 generate_input.py <num_hidden_layers> <num_neurons>")
        print("Example: python3 generate_input.py 2 8")
        sys.exit(1)
    
    try:
        num_hidden_layers = int(sys.argv[1])
        num_neurons = int(sys.argv[2])
        
        if num_hidden_layers < 1 or num_neurons < 1:
            print("Error: Both values must be >= 1")
            sys.exit(1)
        
        generate_input_file(num_hidden_layers, num_neurons)
    except ValueError:
        print("Error: Please provide valid integers")
        sys.exit(1)

