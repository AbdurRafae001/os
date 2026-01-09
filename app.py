#!/usr/bin/env python3
"""
Flask Backend for Neural Network Project Frontend
Handles program execution, output parsing, and rubric verification
"""

from flask import Flask, render_template, jsonify, request, Response
from flask_cors import CORS
import subprocess
import os
import re
import json
import threading
import time
from pathlib import Path

app = Flask(__name__)
CORS(app)

PROJECT_DIR = Path(__file__).parent
INPUT_FILE = PROJECT_DIR / "input.txt"
OUTPUT_FILE = PROJECT_DIR / "output.txt"
EXECUTABLE = PROJECT_DIR / "neural_network"

class RubricChecker:
    """Checks which rubric requirements are met based on code and output"""
    
    def __init__(self):
        self.requirements = {
            "design_architecture": {
                "name": "Design & Architecture",
                "marks": 45,
                "checks": [
                    ("Layer-process mapping", "main.cpp", r"fork\(\)"),
                    ("Neuron-thread mapping", "input_layer.cpp", r"std::thread|thread"),
                    ("Dynamic creation", "main.cpp", r"cin\s*>>"),
                    ("IPC design", "main.cpp", r"mkfifo"),
                    ("Resource lifecycle", "main.cpp", r"unlink"),
                    ("Data flow", "main.cpp", r"waitpid"),
                ]
            },
            "forward_pass": {
                "name": "Forward Pass Implementation",
                "marks": 24,
                "checks": [
                    ("Weighted-sum computation", "input_layer.cpp", r"outputs\[.*\]\s*\+="),
                    ("Thread synchronization", "input_layer.cpp", r"lock_guard<mutex>"),
                    ("Aggregation & IPC", "input_layer.cpp", r"write\(.*forward_write"),
                ]
            },
            "backward_pass": {
                "name": "Backward Pass Simulation",
                "marks": 30,
                "checks": [
                    ("f(x1) computation", "output_layer.cpp", r"f_x1\s*=\s*\(.*\*\s*x\s*\+\s*x\s*\+\s*1"),
                    ("f(x2) computation", "output_layer.cpp", r"f_x2\s*=\s*\(.*\*\s*x\s*-\s*x"),
                    ("Backward propagation", "output_layer.cpp", r"backward_write"),
                    ("Second forward pass", "input_layer.cpp", r"FORWARD PASS 2|Forward Pass 2"),
                ]
            },
            "ipc": {
                "name": "Inter-Process Communication",
                "marks": 18,
                "checks": [
                    ("Correct use of pipes", "main.cpp", r"mkfifo"),
                    ("Proper cleanup", "main.cpp", r"unlink"),
                ]
            },
            "concurrency": {
                "name": "Concurrency Control",
                "marks": 18,
                "checks": [
                    ("Mutex usage", "input_layer.cpp", r"mutex|lock_guard"),
                    ("Thread-safe access", "input_layer.cpp", r"lock_guard<mutex>"),
                ]
            },
            "io_handling": {
                "name": "Input/Output Handling",
                "marks": 15,
                "checks": [
                    ("Reading input.txt", "utils.cpp", r"readValue|readWeights"),
                    ("Writing output.txt", "utils.cpp", r"writeToOutput|output\.txt"),
                ]
            },
            "testing": {
                "name": "Testing & Validation",
                "marks": 15,
                "checks": [
                    ("Correct execution", None, None),  # Checked via output
                    ("Dynamic handling", "main.cpp", r"num_hidden_layers|num_neurons"),
                ]
            },
            "output_clarity": {
                "name": "Clarity of Output",
                "marks": 10,
                "checks": [
                    ("Status messages", None, None),  # Checked via output
                ]
            },
            "project_report": {
                "name": "Project Report",
                "marks": 25,
                "checks": [
                    ("Report exists", "PROJECT_REPORT.md", None),
                ]
            }
        }
    
    def check_code_requirement(self, file_path, pattern):
        """Check if a code pattern exists in a file"""
        if pattern is None:
            return True
        file_full = PROJECT_DIR / file_path
        if not file_full.exists():
            return False
        try:
            with open(file_full, 'r') as f:
                content = f.read()
                return bool(re.search(pattern, content))
        except:
            return False
    
    def check_code_requirement_with_line(self, file_path, pattern):
        """Check if a code pattern exists and return line number and line text"""
        if pattern is None:
            return (True, 0, "")
        file_full = PROJECT_DIR / file_path
        if not file_full.exists():
            return (False, 0, "")
        try:
            with open(file_full, 'r') as f:
                lines = f.readlines()
                for i, line in enumerate(lines, 1):
                    if re.search(pattern, line):
                        return (True, i, line.strip())
                return (False, 0, "")
        except:
            return (False, 0, "")
    
    def find_output_proof_line(self, check_name, output_content):
        """Find a proof line from output for a specific check"""
        lines = output_content.split('\n')
        
        # Map check names to search patterns
        search_patterns = {
            "Correct execution": "SIMULATION COMPLETED",
            "Status messages": "[PROCESS]",
            "Forward Pass 1": "FORWARD PASS 1",
            "Backward Pass": "BACKWARD PASS",
            "Forward Pass 2": "FORWARD PASS 2",
            "f(x1) computation": "f(x1)",
            "f(x2) computation": "f(x2)",
            "Process creation": "[PROCESS]",
            "Thread creation": "[THREAD",
            "Correct use of pipes": "[FIFO]",
            "Proper cleanup": "[UNLINK]",
            "Weighted-sum computation": "weighted",
            "Mutex usage": "mutex",
            "Dynamic configuration": "NETWORK CONFIGURATION",
        }
        
        pattern = search_patterns.get(check_name, check_name.lower())
        
        # Find the most relevant line
        best_match = ""
        best_score = 0
        
        for i, line in enumerate(lines, 1):
            line_lower = line.lower()
            pattern_lower = pattern.lower()
            
            if pattern_lower in line_lower:
                # Score based on how close the match is and line length
                score = len(pattern) / max(len(line), 1)
                if pattern_lower == line_lower.strip()[:len(pattern)]:
                    score += 1  # Exact start match
                
                if score > best_score:
                    best_score = score
                    best_match = line.strip()
        
        if best_match:
            return best_match[:250]  # Return first 250 chars
        
        return ""
    
    def check_output_requirement(self, requirement_name, output_content=None):
        """Check if output shows a requirement"""
        if output_content is None:
            if not OUTPUT_FILE.exists():
                return False
            try:
                with open(OUTPUT_FILE, 'r') as f:
                    output_content = f.read()
            except:
                return False
        
        checks = {
            "Correct execution": "SIMULATION COMPLETED SUCCESSFULLY" in output_content,
            "Status messages": "PROCESS STARTED" in output_content or "THREADS" in output_content or "PROCESS]" in output_content,
            "Forward Pass 1": "FORWARD PASS 1" in output_content or "Forward Pass 1" in output_content,
            "Backward Pass": "BACKWARD PASS" in output_content or "Backward Pass" in output_content,
            "Forward Pass 2": "FORWARD PASS 2" in output_content or "Forward Pass 2" in output_content,
            "f(x1) computation": "f(x1)" in output_content and "=" in output_content,
            "f(x2) computation": "f(x2)" in output_content and "=" in output_content,
            "Process creation": "fork()" in output_content or "[PROCESS]" in output_content,
            "Thread creation": "[THREAD" in output_content or "threads" in output_content.lower(),
            "IPC FIFO creation": "[FIFO]" in output_content or "mkfifo" in output_content.lower(),
            "IPC communication": "[IPC]" in output_content or "via pipe" in output_content.lower(),
            "Resource cleanup": "[UNLINK]" in output_content or "[CLEANUP]" in output_content,
            "Weighted sum": "weighted" in output_content.lower() or "weighted_sum" in output_content.lower(),
            "Mutex usage": "mutex" in output_content.lower(),
            "Dynamic configuration": "NETWORK CONFIGURATION" in output_content or "Hidden Layers:" in output_content,
        }
        return checks.get(requirement_name, False)
    
    def analyze_output(self):
        """Analyze output.txt for all rubric requirements"""
        if not OUTPUT_FILE.exists():
            return {}
        
        try:
            with open(OUTPUT_FILE, 'r') as f:
                output_content = f.read()
            
            # Ensure we have content
            if len(output_content.strip()) == 0:
                return {}
        except Exception as e:
            print(f"Error reading output file: {e}")
            return {}
        
        # Analyze output for each requirement
        analysis = {}
        
        # Design & Architecture
        analysis["design_architecture"] = {
            "Layer-process mapping": "[PROCESS]" in output_content and "fork()" in output_content,
            "Neuron-thread mapping": "[THREAD" in output_content,
            "Dynamic creation": "NETWORK CONFIGURATION" in output_content,
            "IPC design": "[FIFO]" in output_content,
            "Resource lifecycle": "[UNLINK]" in output_content,
            "Data flow": "FORWARD PASS" in output_content and "BACKWARD PASS" in output_content,
        }
        
        # Forward Pass
        analysis["forward_pass"] = {
            "Weighted-sum computation": "weighted" in output_content.lower(),
            "Thread synchronization": "mutex" in output_content.lower() or "[THREAD" in output_content,
            "Aggregation & IPC": "[IPC]" in output_content and "Sent" in output_content,
        }
        
        # Backward Pass
        analysis["backward_pass"] = {
            "f(x1) computation": "f(x1)" in output_content and "=" in output_content,
            "f(x2) computation": "f(x2)" in output_content and "=" in output_content,
            "Backward propagation": "BACKWARD PASS" in output_content,
            "Second forward pass": "FORWARD PASS 2" in output_content,
        }
        
        # IPC
        analysis["ipc"] = {
            "Correct use of pipes": "[FIFO]" in output_content or "mkfifo" in output_content.lower(),
            "Proper cleanup": "[UNLINK]" in output_content or "[CLEANUP]" in output_content or "unlink" in output_content.lower(),
        }
        
        # Concurrency
        analysis["concurrency"] = {
            "Mutex usage": "mutex" in output_content.lower(),
            "Thread-safe access": "[THREAD" in output_content and "mutex" in output_content.lower(),
        }
        
        # I/O Handling
        analysis["io_handling"] = {
            "Reading input.txt": "[INPUT]" in output_content and "input.txt" in output_content.lower(),
            "Writing output.txt": "output.txt" in output_content.lower() or len(output_content) > 100,
        }
        
        # Testing
        analysis["testing"] = {
            "Correct execution": "SIMULATION COMPLETED SUCCESSFULLY" in output_content,
            "Dynamic handling": "NETWORK CONFIGURATION" in output_content,
        }
        
        # Output Clarity
        analysis["output_clarity"] = {
            "Status messages": "[PROCESS]" in output_content or "[THREAD" in output_content or "[IPC]" in output_content,
        }
        
        # Project Report (check file)
        analysis["project_report"] = {
            "Report exists": (PROJECT_DIR / "PROJECT_REPORT.md").exists(),
        }
        
        return analysis
    
    def verify_all(self):
        """Verify all rubric requirements based on output analysis"""
        # Analyze output first
        output_analysis = self.analyze_output()
        
        results = {}
        total_marks = 0
        achieved_marks = 0
        
        for key, req in self.requirements.items():
            checks_passed = 0
            total_checks = len(req["checks"])
            check_details = []
            
            # Get output analysis for this requirement
            req_analysis = output_analysis.get(key, {})
            
            for check_name, file_path, pattern in req["checks"]:
                passed = False
                evidence = ""
                output_proof = ""
                code_location = ""
                code_line = ""
                
                if file_path:
                    # Check code
                    passed, code_line_num, code_line_text = self.check_code_requirement_with_line(file_path, pattern)
                    if passed:
                        evidence = f"Found in {file_path}"
                        code_location = file_path
                        code_line = code_line_text
                else:
                    # Check output
                    passed = req_analysis.get(check_name, False)
                    if passed:
                        evidence = "Found in output.txt"
                        # Get output content for proof
                        global _cached_output_content
                        if _cached_output_content:
                            output_proof = self.find_output_proof_line(check_name, _cached_output_content)
                        elif OUTPUT_FILE.exists():
                            try:
                                with open(OUTPUT_FILE, 'r') as f:
                                    output_content_for_proof = f.read()
                                output_proof = self.find_output_proof_line(check_name, output_content_for_proof)
                            except:
                                output_proof = ""
                        else:
                            output_proof = ""
                
                if passed:
                    checks_passed += 1
                
                check_details.append({
                    "name": check_name,
                    "passed": passed,
                    "evidence": evidence,
                    "output_proof": output_proof,
                    "code_location": code_location,
                    "code_line": code_line
                })
            
            # Calculate marks (proportional to checks passed)
            if total_checks > 0:
                percentage = checks_passed / total_checks
                achieved = int(req["marks"] * percentage)
            else:
                achieved = req["marks"]
            
            achieved_marks += achieved
            total_marks += req["marks"]
            
            results[key] = {
                "name": req["name"],
                "marks": req["marks"],
                "achieved": achieved,
                "percentage": int((achieved / req["marks"]) * 100) if req["marks"] > 0 else 100,
                "checks_passed": checks_passed,
                "total_checks": total_checks,
                "status": "complete" if achieved == req["marks"] else "partial",
                "check_details": check_details
            }
        
        results["_summary"] = {
            "total_marks": total_marks,
            "achieved_marks": achieved_marks,
            "percentage": int((achieved_marks / total_marks) * 100) if total_marks > 0 else 0
        }
        
        return results

_cached_output_content = ""
rubric_checker = RubricChecker()

@app.route('/')
def index():
    """Main page"""
    return render_template('index.html')

@app.route('/api/rubric/check', methods=['GET'])
def check_rubric():
    """Check rubric requirements"""
    results = rubric_checker.verify_all()
    return jsonify(results)

@app.route('/api/input/read', methods=['GET'])
def read_input():
    """Read current input.txt"""
    try:
        with open(INPUT_FILE, 'r') as f:
            content = f.read()
        return jsonify({"success": True, "content": content})
    except Exception as e:
        return jsonify({"success": False, "error": str(e)}), 500

@app.route('/api/input/write', methods=['POST'])
def write_input():
    """Update input.txt"""
    try:
        data = request.json
        content = data.get('content', '')
        with open(INPUT_FILE, 'w') as f:
            f.write(content)
        return jsonify({"success": True})
    except Exception as e:
        return jsonify({"success": False, "error": str(e)}), 500

@app.route('/api/input/generate', methods=['POST'])
def generate_input():
    """Generate input.txt for given configuration"""
    try:
        import random
        data = request.json
        num_hidden_layers = int(data.get('num_hidden_layers', 2))
        num_neurons = int(data.get('num_neurons', 8))
        
        content_lines = []
        
        # 1. Input values (2 values)
        content_lines.append(f"{random.uniform(0.5, 2.0):.1f}, {random.uniform(0.5, 2.0):.1f}")
        
        # 2. Input layer weights (2 neurons × num_neurons)
        for i in range(2):
            weights = [f"{random.uniform(0.1, 1.0):.1f}" for _ in range(num_neurons)]
            content_lines.append(", ".join(weights))
        
        # 3. Hidden layer weights (num_hidden_layers × num_neurons × num_neurons)
        for layer in range(num_hidden_layers):
            for neuron in range(num_neurons):
                weights = [f"{random.uniform(0.1, 1.0):.1f}" for _ in range(num_neurons)]
                content_lines.append(", ".join(weights))
        
        # 4. Output layer weights (num_neurons × num_neurons)
        for neuron in range(num_neurons):
            weights = [f"{random.uniform(0.1, 1.0):.1f}" for _ in range(num_neurons)]
            content_lines.append(", ".join(weights))
        
        content = "\n".join(content_lines) + "\n"
        
        with open(INPUT_FILE, 'w') as f:
            f.write(content)
        
        # Calculate totals
        total = 2 + (2 * num_neurons) + (num_hidden_layers * num_neurons * num_neurons) + (num_neurons * num_neurons)
        
        return jsonify({
            "success": True,
            "total_values": total,
            "content": content
        })
    except Exception as e:
        return jsonify({"success": False, "error": str(e)}), 500

@app.route('/api/program/run', methods=['POST'])
def run_program():
    """Run the neural network program"""
    try:
        data = request.json
        num_hidden_layers = data.get('num_hidden_layers', '2')
        num_neurons = data.get('num_neurons', '8')
        
        # Clear output file
        if OUTPUT_FILE.exists():
            OUTPUT_FILE.unlink()
        
        # Build command
        cmd = [str(EXECUTABLE)]
        input_data = f"{num_hidden_layers}\n{num_neurons}\n"
        
        # Run program
        process = subprocess.Popen(
            cmd,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            cwd=str(PROJECT_DIR)
        )
        
        stdout, stderr = process.communicate(input=input_data, timeout=30)
        
        # Read output file
        output_content = ""
        if OUTPUT_FILE.exists():
            with open(OUTPUT_FILE, 'r') as f:
                output_content = f.read()
        
        return jsonify({
            "success": True,
            "stdout": stdout,
            "stderr": stderr,
            "output": output_content,
            "exit_code": process.returncode
        })
    except subprocess.TimeoutExpired:
        return jsonify({"success": False, "error": "Program execution timeout"}), 500
    except Exception as e:
        return jsonify({"success": False, "error": str(e)}), 500

@app.route('/api/output/read', methods=['GET'])
def read_output():
    """Read output.txt"""
    try:
        if OUTPUT_FILE.exists():
            with open(OUTPUT_FILE, 'r') as f:
                content = f.read()
            return jsonify({"success": True, "content": content})
        else:
            return jsonify({"success": True, "content": ""})
    except Exception as e:
        return jsonify({"success": False, "error": str(e)}), 500

@app.route('/api/code/read', methods=['GET'])
def read_code():
    """Read source code file"""
    try:
        file_path = request.args.get('file')
        if not file_path:
            return jsonify({"success": False, "error": "File parameter required"}), 400
        
        file_full = PROJECT_DIR / file_path
        if not file_full.exists() or not str(file_full).startswith(str(PROJECT_DIR)):
            return jsonify({"success": False, "error": "Invalid file path"}), 400
        
        with open(file_full, 'r') as f:
            content = f.read()
        
        return jsonify({"success": True, "content": content})
    except Exception as e:
        return jsonify({"success": False, "error": str(e)}), 500

if __name__ == '__main__':
    # Make sure executable exists
    if not EXECUTABLE.exists():
        print(f"Warning: {EXECUTABLE} not found. Please compile first with 'make'")
    
    # Get port from environment variable (for deployment) or default to 5000
    port = int(os.environ.get('PORT', 5000))
    # Debug mode only in development
    debug = os.environ.get('FLASK_ENV') != 'production'
    
    app.run(debug=debug, host='0.0.0.0', port=port)

