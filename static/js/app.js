// API Base URL
const API_BASE = '';

// State
let currentOutput = '';
let rubricData = null;

// Initialize
document.addEventListener('DOMContentLoaded', function() {
    checkConnection();
    loadInputFile();
    checkRubric();
    updateInputInfo();
    setInterval(checkConnection, 5000);
    
    // Update input info when values change
    document.getElementById('num-layers').addEventListener('input', updateInputInfo);
    document.getElementById('num-neurons').addEventListener('input', updateInputInfo);
});

// Connection check
async function checkConnection() {
    try {
        const response = await fetch(`${API_BASE}/api/rubric/check`);
        if (response.ok) {
            document.getElementById('connection-status').style.color = '#4caf50';
            document.getElementById('connection-text').textContent = 'Connected';
        } else {
            throw new Error('Not connected');
        }
    } catch (error) {
        document.getElementById('connection-status').style.color = '#dc3545';
        document.getElementById('connection-text').textContent = 'Disconnected';
    }
}

// Tab switching
function showTab(tabName) {
    // Hide all tabs
    document.querySelectorAll('.tab-content').forEach(tab => {
        tab.classList.remove('active');
    });
    
    // Remove active class from nav buttons
    document.querySelectorAll('.nav-tab').forEach(btn => {
        btn.classList.remove('active');
    });
    
    // Show selected tab
    document.getElementById(tabName).classList.add('active');
    
    // Add active to clicked button
    event.target.classList.add('active');
    
    // Auto-refresh if needed
    if (tabName === 'output') {
        refreshOutput();
    }
}

// Run program
async function runProgram() {
    const numLayers = document.getElementById('num-layers').value;
    const numNeurons = document.getElementById('num-neurons').value;
    const runBtn = document.getElementById('run-btn-text');
    const statusBox = document.getElementById('run-status');
    
    if (!numLayers || !numNeurons) {
        showStatus(statusBox, 'error', 'Please enter both number of layers and neurons');
        return;
    }
    
    // Update UI
    runBtn.innerHTML = '<span class="loading"></span> Running...';
    runBtn.parentElement.disabled = true;
    showStatus(statusBox, 'info', 'Starting program execution...');
    
    try {
        const response = await fetch(`${API_BASE}/api/program/run`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify({
                num_hidden_layers: numLayers,
                num_neurons: numNeurons
            })
        });
        
        const data = await response.json();
        
        if (data.success) {
            showStatus(statusBox, 'success', 'Program executed successfully!');
            currentOutput = data.output || '';
            
            // Show Check Rubric button
            document.getElementById('check-rubric-btn').style.display = 'inline-block';
            
            // Update output display if on output tab
            if (document.getElementById('output').classList.contains('active')) {
                displayOutput(data.output);
            }
            
            // Update architecture diagram
            updateArchitecture(numLayers, numNeurons);
        } else {
            showStatus(statusBox, 'error', `Error: ${data.error || 'Unknown error'}`);
        }
    } catch (error) {
        showStatus(statusBox, 'error', `Network error: ${error.message}`);
    } finally {
        runBtn.innerHTML = '🚀 Run Program';
        runBtn.parentElement.disabled = false;
    }
}

// Display output
function displayOutput(output) {
    const outputDisplay = document.getElementById('output-display');
    if (output && output.trim()) {
        outputDisplay.textContent = output;
        outputDisplay.scrollTop = outputDisplay.scrollHeight;
    } else {
        outputDisplay.innerHTML = '<p class="placeholder">No output available. Run the program first.</p>';
    }
}

// Refresh output
async function refreshOutput() {
    try {
        const response = await fetch(`${API_BASE}/api/output/read`);
        const data = await response.json();
        
        if (data.success) {
            currentOutput = data.content || '';
            displayOutput(data.content);
        }
    } catch (error) {
        console.error('Error refreshing output:', error);
    }
}

// Clear output
function clearOutput() {
    document.getElementById('output-display').innerHTML = '<p class="placeholder">Output cleared.</p>';
}

// Download output
function downloadOutput() {
    if (!currentOutput) {
        alert('No output to download');
        return;
    }
    
    const blob = new Blob([currentOutput], { type: 'text/plain' });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download = 'output.txt';
    a.click();
    URL.revokeObjectURL(url);
}

// Check rubric
async function checkRubric() {
    const resultsDiv = document.getElementById('rubric-results');
    const statusBox = document.getElementById('run-status');
    
    showStatus(statusBox, 'info', 'Analyzing output and checking rubric requirements...');
    resultsDiv.style.display = 'none';
    
    try {
        const response = await fetch(`${API_BASE}/api/rubric/check`);
        const data = await response.json();
        
        rubricData = data;
        displayRubric(data);
        resultsDiv.style.display = 'block';
        showStatus(statusBox, 'success', 'Rubric analysis complete!');
    } catch (error) {
        console.error('Error checking rubric:', error);
        showStatus(statusBox, 'error', `Error: ${error.message}`);
        resultsDiv.innerHTML = '<p class="error">Error loading rubric status. Please try again.</p>';
        resultsDiv.style.display = 'block';
    }
}

// Display rubric
function displayRubric(data) {
    const resultsDiv = document.getElementById('rubric-results');
    
    let html = `
        <div class="rubric-results-container">
            <h2 class="rubric-title">📋 Rubric Requirements Verification</h2>
            
            <div class="rubric-details">
    `;
    
    for (const [key, item] of Object.entries(data)) {
        if (key === '_summary') continue;
        
        const statusClass = item.status === 'complete' ? 'complete' : 
                           item.status === 'partial' ? 'partial' : '';
        const statusIcon = item.status === 'complete' ? '✅' : 
                          item.status === 'partial' ? '⚠️' : '❌';
        
        html += `
            <div class="rubric-item-modern ${statusClass}">
                <div class="rubric-item-header-modern">
                    <div class="rubric-item-name-modern">
                        ${statusIcon} <strong>${item.name}</strong>
                    </div>
                </div>
                <div class="check-details-modern">
        `;
        
        // Show individual check details
        if (item.check_details && item.check_details.length > 0) {
            item.check_details.forEach(check => {
                if (!check.passed) return; // Only show passed checks
                
                html += `
                    <div class="check-item-modern">
                        <div class="check-header-modern">
                            <span class="check-icon">✅</span>
                            <span class="check-name">${check.name}</span>
                        </div>
                `;
                
                // Show output proof
                if (check.output_proof) {
                    html += `
                        <div class="proof-section">
                            <div class="proof-label">📤 Proof from Output:</div>
                            <div class="proof-box output-proof">
                                <code>${escapeHtml(check.output_proof)}</code>
                            </div>
                            <button class="proof-link-btn" onclick="showInOutput('${encodeURIComponent(check.output_proof)}')">
                                🔍 Show in Output
                            </button>
                        </div>
                    `;
                }
                
                // Show code location
                if (check.code_location) {
                    html += `
                        <div class="proof-section">
                            <div class="proof-label">💻 Implementation in Code:</div>
                            <div class="proof-box code-proof">
                                <code>${escapeHtml(check.code_line || 'Found in ' + check.code_location)}</code>
                            </div>
                            <button class="proof-link-btn" onclick="showInCode('${check.code_location}', '${escapeHtml(check.code_line)}')">
                                📖 View in ${check.code_location}
                            </button>
                        </div>
                    `;
                }
                
                html += `</div>`;
            });
        }
        
        html += `
                </div>
            </div>
        `;
    }
    
    html += `
            </div>
        </div>
    `;
    
    resultsDiv.innerHTML = html;
    
    // Scroll to results
    resultsDiv.scrollIntoView({ behavior: 'smooth', block: 'nearest' });
}

// Helper function to escape HTML
function escapeHtml(text) {
    const div = document.createElement('div');
    div.textContent = text;
    return div.innerHTML;
}

// Show proof in output
function showInOutput(searchText) {
    // Switch to output tab manually
    document.querySelectorAll('.tab-content').forEach(tab => {
        tab.classList.remove('active');
    });
    document.querySelectorAll('.nav-tab').forEach(btn => {
        btn.classList.remove('active');
    });
    document.getElementById('output').classList.add('active');
    const outputTabBtn = Array.from(document.querySelectorAll('.nav-tab')).find(btn => btn.textContent.includes('Output'));
    if (outputTabBtn) outputTabBtn.classList.add('active');
    
    setTimeout(() => {
        refreshOutput();
        setTimeout(() => {
            const outputDisplay = document.getElementById('output-display');
            const content = outputDisplay.textContent;
            const searchLower = decodeURIComponent(searchText).toLowerCase();
            const index = content.toLowerCase().indexOf(searchLower);
            if (index !== -1) {
                // Scroll to the found text
                const lineHeight = 20;
                const lineNumber = Math.floor(index / 80);
                outputDisplay.scrollTop = lineNumber * lineHeight;
                // Highlight
                outputDisplay.style.backgroundColor = '#2d5016';
                setTimeout(() => {
                    outputDisplay.style.backgroundColor = '#1e1e1e';
                }, 2000);
            }
        }, 500);
    }, 100);
}

// Show code location
function showInCode(filename, codeLine) {
    // Switch to output tab to show code snippet from output
    document.querySelectorAll('.tab-content').forEach(tab => {
        tab.classList.remove('active');
    });
    document.querySelectorAll('.nav-tab').forEach(btn => {
        btn.classList.remove('active');
    });
    document.getElementById('output').classList.add('active');
    const outputTabBtn = Array.from(document.querySelectorAll('.nav-tab')).find(btn => btn.textContent.includes('Output'));
    if (outputTabBtn) outputTabBtn.classList.add('active');
    
    // Also load in code tab
    setTimeout(() => {
        document.getElementById('code-file-select').value = filename;
        loadCodeFile();
        
        // Show code snippet in output tab
        refreshOutput();
        setTimeout(() => {
            const outputDisplay = document.getElementById('output-display');
            const content = outputDisplay.textContent;
            
            // Search for code-related content in output
            let found = false;
            let searchText = "";
            
            // Try to find the code line or file name in output
            if (codeLine && codeLine.trim()) {
                // Extract key parts from code line
                const codeParts = codeLine.split(/\s+/).filter(p => p.length > 2);
                for (const part of codeParts.slice(0, 3)) {
                    const index = content.toLowerCase().indexOf(part.toLowerCase());
                    if (index !== -1) {
                        searchText = part;
                        found = true;
                        break;
                    }
                }
            }
            
            // If not found, search for filename
            if (!found) {
                const fileBase = filename.replace('.cpp', '').replace('.h', '').toLowerCase();
                const index = content.toLowerCase().indexOf(fileBase);
                if (index !== -1) {
                    searchText = fileBase;
                    found = true;
                }
            }
            
            if (found && searchText) {
                // Scroll to found location
                const index = content.toLowerCase().indexOf(searchText.toLowerCase());
                const lineHeight = 20;
                const lineNumber = Math.floor(index / 80);
                outputDisplay.scrollTop = Math.max(0, lineNumber * lineHeight - 100);
                
                // Highlight
                outputDisplay.style.backgroundColor = '#2d5016';
                setTimeout(() => {
                    outputDisplay.style.backgroundColor = '#1e1e1e';
                }, 2000);
            }
            
            // Always show code info box
            const codeInfo = document.createElement('div');
            codeInfo.className = 'code-info-box';
            codeInfo.innerHTML = `
                <div style="background: #2d2d2d; color: #f8f8f2; padding: 15px; border-radius: 8px; margin: 10px 0; border-left: 4px solid #667eea;">
                    <strong>💻 Code Implementation: ${filename}</strong><br>
                    ${codeLine ? `<code style="color: #a6e22e; display: block; margin-top: 8px;">${escapeHtml(codeLine)}</code>` : ''}
                    <small style="color: #858585; display: block; margin-top: 8px;">This code is implemented in ${filename}. Check the "View Code" tab to see the full source file.</small>
                </div>
            `;
            outputDisplay.parentNode.insertBefore(codeInfo, outputDisplay);
            setTimeout(() => codeInfo.remove(), 8000);
        }, 500);
    }, 100);
}

// Load code file
async function loadCodeFile() {
    const select = document.getElementById('code-file-select');
    const file = select.value;
    const codeDisplay = document.getElementById('code-display');
    
    if (!file) {
        codeDisplay.innerHTML = '<p class="placeholder">Please select a file.</p>';
        return;
    }
    
    codeDisplay.innerHTML = '<p>Loading...</p>';
    
    try {
        const response = await fetch(`${API_BASE}/api/code/read?file=${encodeURIComponent(file)}`);
        const data = await response.json();
        
        if (data.success) {
            formatCode(data.content, codeDisplay);
        } else {
            codeDisplay.innerHTML = `<p class="error">Error: ${data.error}</p>`;
        }
    } catch (error) {
        codeDisplay.innerHTML = `<p class="error">Network error: ${error.message}</p>`;
    }
}

// Format code with syntax highlighting
function formatCode(code, container) {
    const lines = code.split('\n');
    let html = '<pre>';
    
    const keywords = ['int', 'void', 'if', 'else', 'for', 'while', 'return', 'class', 'struct', 'namespace', 'using', 'include', 'define', 'const', 'static', 'auto', 'vector', 'string', 'double', 'bool', 'char', 'size_t', 'pid_t', 'mutex', 'thread'];
    const operators = ['=', '==', '!=', '<=', '>=', '<', '>', '&&', '||', '+', '-', '*', '/', '%', '&', '|', '^', '<<', '>>'];
    
    lines.forEach((line, index) => {
        let formattedLine = escapeHtml(line);
        const lineNum = (index + 1).toString().padStart(4, ' ');
        
        // Highlight keywords
        keywords.forEach(keyword => {
            const regex = new RegExp(`\\b${keyword}\\b`, 'g');
            formattedLine = formattedLine.replace(regex, `<span class="keyword">${keyword}</span>`);
        });
        
        // Highlight strings
        formattedLine = formattedLine.replace(/"([^"]*)"/g, '<span class="string">"$1"</span>');
        formattedLine = formattedLine.replace(/'([^']*)'/g, '<span class="string">\'$1\'</span>');
        
        // Highlight comments
        formattedLine = formattedLine.replace(/\/\/.*$/g, '<span class="comment">$&</span>');
        formattedLine = formattedLine.replace(/\/\*[\s\S]*?\*\//g, '<span class="comment">$&</span>');
        
        // Highlight numbers
        formattedLine = formattedLine.replace(/\b\d+\.?\d*\b/g, '<span class="number">$&</span>');
        
        // Highlight function calls
        formattedLine = formattedLine.replace(/(\w+)\s*\(/g, '<span class="function">$1</span>(');
        
        html += `<span class="code-line"><span class="line-number">${lineNum}</span>${formattedLine}</span>\n`;
    });
    
    html += '</pre>';
    container.innerHTML = html;
}

// Load input file
async function loadInputFile() {
    try {
        const response = await fetch(`${API_BASE}/api/input/read`);
        const data = await response.json();
        
        if (data.success) {
            document.getElementById('input-editor').value = data.content || '';
            showInputStatus('success', 'Input file loaded successfully');
        } else {
            showInputStatus('error', `Error: ${data.error}`);
        }
    } catch (error) {
        showInputStatus('error', `Network error: ${error.message}`);
    }
}

// Save input file
async function saveInputFile() {
    const content = document.getElementById('input-editor').value;
    const statusBox = document.getElementById('input-status');
    
    try {
        const response = await fetch(`${API_BASE}/api/input/write`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify({ content: content })
        });
        
        const data = await response.json();
        
        if (data.success) {
            showInputStatus('success', 'Input file saved successfully!');
        } else {
            showInputStatus('error', `Error: ${data.error}`);
        }
    } catch (error) {
        showInputStatus('error', `Network error: ${error.message}`);
    }
}

// Reset input file
async function resetInputFile() {
    if (!confirm('Reset input.txt to default? This will overwrite current content.')) {
        return;
    }
    
    // Default input.txt content (2 layers, 8 neurons)
    const defaultContent = `1.2, 0.5  
0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8  
0.9, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7
0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8  
0.9, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7  
0.8, 0.7, 0.6, 0.5, 0.4, 0.3, 0.2, 0.1
0.3, 0.5, 0.7, 0.1, 0.4, 0.2, 0.8, 0.9
0.5, 0.4, 0.6, 0.1, 0.2, 0.7, 0.9, 0.3
0.6, 0.1, 0.4, 0.7, 0.9, 0.2, 0.5, 0.8
0.2, 0.9, 0.5, 0.3, 0.6, 0.4, 0.1, 0.8
0.3, 0.6, 0.7, 0.2, 0.5, 0.8, 0.4, 0.1
0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8  
0.9, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7  
0.8, 0.7, 0.6, 0.5, 0.4, 0.3, 0.2, 0.1
0.3, 0.5, 0.7, 0.1, 0.4, 0.2, 0.8, 0.9  
0.5, 0.4, 0.6, 0.1, 0.2, 0.7, 0.9, 0.3  
0.6, 0.1, 0.4, 0.7, 0.9, 0.2, 0.5, 0.8  
0.2, 0.9, 0.5, 0.3, 0.6, 0.4, 0.1, 0.8
0.3, 0.6, 0.7, 0.2, 0.5, 0.8, 0.4, 0.1
0.2, 0.3, 0.5, 0.7, 0.9, 0.1, 0.4, 0.6  
0.8, 0.5, 0.2, 0.1, 0.6, 0.9, 0.3, 0.4  
0.6, 0.4, 0.7, 0.2, 0.8, 0.1, 0.9, 0.5  
0.3, 0.9, 0.6, 0.7, 0.2, 0.4, 0.1, 0.8  
0.5, 0.8, 0.3, 0.9, 0.6, 0.4, 0.2, 0.7
0.7, 0.2, 0.9, 0.4, 0.3, 0.6, 0.5, 0.1
0.9, 0.6, 0.4, 0.3, 0.1, 0.5, 0.7, 0.8
0.1, 0.7, 0.8, 0.6, 0.5, 0.9, 0.4, 0.2
`;
    
    document.getElementById('input-editor').value = defaultContent;
    await saveInputFile();
}

// Update architecture diagram
function updateArchitecture(numLayers, numNeurons) {
    // Update hidden layer 1
    const h1Neurons = document.getElementById('arch-h1-neurons');
    const h1Note = document.getElementById('arch-h1-note');
    if (h1Neurons) h1Neurons.textContent = `T${numNeurons}`;
    if (h1Note) h1Note.textContent = `${numNeurons} Neurons (Dynamic)`;
    
    // Update hidden layer 2 (if exists)
    if (parseInt(numLayers) >= 2) {
        const h2Neurons = document.getElementById('arch-h2-neurons');
        const h2Note = document.getElementById('arch-h2-note');
        if (h2Neurons) h2Neurons.textContent = `T${numNeurons}`;
        if (h2Note) h2Note.textContent = `${numNeurons} Neurons (Dynamic)`;
    }
    
    // Update output layer
    const outNeurons = document.getElementById('arch-out-neurons');
    const outNote = document.getElementById('arch-out-note');
    if (outNeurons) outNeurons.textContent = `T${numNeurons}`;
    if (outNote) outNote.textContent = `${numNeurons} Neurons (Dynamic)`;
}

// Show status
function showStatus(box, type, message) {
    box.className = `status-box ${type}`;
    box.textContent = message;
    box.style.display = 'block';
}

function showInputStatus(type, message) {
    showStatus(document.getElementById('input-status'), type, message);
}

