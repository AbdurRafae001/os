#!/bin/bash
# Startup script for the Neural Network Frontend

echo "🧠 Neural Network Project - Frontend Startup"
echo "=========================================="
echo ""

# Check if neural_network executable exists
if [ ! -f "neural_network" ]; then
    echo "⚠️  Executable not found. Compiling..."
    make clean
    make
    if [ $? -ne 0 ]; then
        echo "❌ Compilation failed. Please fix errors and try again."
        exit 1
    fi
    echo "✅ Compilation successful!"
    echo ""
fi

# Setup virtual environment
VENV_DIR="venv"
if [ ! -d "$VENV_DIR" ]; then
    echo "📦 Creating virtual environment..."
    python3 -m venv "$VENV_DIR"
    if [ $? -ne 0 ]; then
        echo "❌ Failed to create virtual environment."
        echo "   Please install python3-venv: sudo apt install python3-venv"
        exit 1
    fi
    echo "✅ Virtual environment created!"
    echo ""
fi

# Activate virtual environment
echo "🔌 Activating virtual environment..."
source "$VENV_DIR/bin/activate"

# Check Python dependencies
echo "📦 Checking Python dependencies..."
python -c "import flask" 2>/dev/null
if [ $? -ne 0 ]; then
    echo "⚠️  Flask not found. Installing dependencies..."
    pip install -r requirements.txt
    if [ $? -ne 0 ]; then
        echo "❌ Failed to install dependencies."
        deactivate
        exit 1
    fi
    echo "✅ Dependencies installed!"
    echo ""
fi

# Start Flask server
echo "🚀 Starting Flask server..."
echo "   Open http://localhost:5000 in your browser"
echo "   Press Ctrl+C to stop"
echo ""
python app.py

