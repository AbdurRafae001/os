#!/bin/bash
# Kill any process on port 5000, then start Flask frontend

set -e

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PORT=5000

echo "🔎 Checking port ${PORT}..."
if pids=$(sudo lsof -t -i :"${PORT}" 2>/dev/null); then
  if [ -n "$pids" ]; then
    echo "⚠️  Killing processes on port ${PORT}: $pids"
    echo "$pids" | xargs -r sudo kill -9
  else
    echo "✅ Port ${PORT} is free."
  fi
else
  echo "✅ Port ${PORT} is free."
fi

cd "$PROJECT_DIR"

echo "🧠 Starting Flask frontend..."
if [ ! -d "venv" ]; then
  echo "📦 Creating virtual environment..."
  python3 -m venv venv
fi

echo "🔌 Activating virtual environment..."
source venv/bin/activate

echo "📦 Ensuring dependencies..."
pip install -q -r requirements.txt

echo "🚀 Launching app.py on http://localhost:${PORT}"
python app.py

