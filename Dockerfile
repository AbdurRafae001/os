# Multi-stage Dockerfile for Neural Network Flask App
FROM ubuntu:22.04 as builder

# Install build dependencies
RUN apt-get update && apt-get install -y \
    g++ \
    make \
    && rm -rf /var/lib/apt/lists/*

# Copy source files
WORKDIR /app
COPY *.cpp *.h Makefile ./

# Build the C++ executable
RUN make clean && make

# Python runtime stage
FROM python:3.12-slim

# Install runtime dependencies (g++ might be needed for some Python packages)
RUN apt-get update && apt-get install -y \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy built executable from builder stage
COPY --from=builder /app/neural_network /app/neural_network

# Copy Python files
COPY *.py requirements.txt ./
COPY templates/ ./templates/
COPY static/ ./static/

# Copy input file (if needed)
COPY input.txt ./

# Create virtual environment and install dependencies
RUN python3 -m venv venv && \
    venv/bin/pip install --upgrade pip && \
    venv/bin/pip install -r requirements.txt

# Make executable... executable
RUN chmod +x /app/neural_network

# Expose port
EXPOSE 5000

# Set environment variables
ENV FLASK_APP=app.py
ENV FLASK_ENV=production

# Run the application
CMD ["venv/bin/python", "app.py"]

