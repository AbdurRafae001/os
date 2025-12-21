#!/bin/bash
# One-time setup script for virtual environment

echo "🔧 Setting up Python Virtual Environment"
echo "========================================"
echo ""

# Check if python3-venv is installed
if ! python3 -m venv --help &>/dev/null; then
    echo "⚠️  python3-venv not found. Installing..."
    echo "   Please run: sudo apt install python3-venv"
    echo ""
    read -p "Press Enter after installing python3-venv, or Ctrl+C to cancel..."
fi

# Create virtual environment
if [ ! -d "venv" ]; then
    echo "📦 Creating virtual environment..."
    python3 -m venv venv
    if [ $? -ne 0 ]; then
        echo "❌ Failed to create virtual environment."
        exit 1
    fi
    echo "✅ Virtual environment created!"
else
    echo "✅ Virtual environment already exists!"
fi

# Activate and install dependencies
echo ""
echo "📦 Installing Python dependencies..."
source venv/bin/activate
pip install -r requirements.txt

if [ $? -eq 0 ]; then
    echo ""
    echo "✅ Setup complete!"
    echo ""
    echo "To start the frontend, run:"
    echo "   ./start_frontend.sh"
    echo ""
    echo "Or manually:"
    echo "   source venv/bin/activate"
    echo "   python app.py"
else
    echo "❌ Failed to install dependencies."
    deactivate
    exit 1
fi

deactivate

