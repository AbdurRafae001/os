# Deployment Guide - Free Hosting Options

This guide covers deploying the Neural Network Flask application to free hosting platforms.

## 🚀 Option 1: Render (Recommended - Easiest)

**Free Tier:** 750 hours/month (enough for 24/7)

### Steps:

1. **Create Account:**
   - Go to https://render.com
   - Sign up with GitHub (recommended)

2. **Create New Web Service:**
   - Click "New +" → "Web Service"
   - Connect your GitHub repository
   - Select this repository

3. **Configure:**
   - **Name:** neural-network-frontend
   - **Environment:** Python 3
   - **Build Command:**
     ```bash
     apt-get update && apt-get install -y g++ make && make clean && make
     ```
   - **Start Command:**
     ```bash
     pip install -r requirements.txt && python app.py
     ```
   - **Environment Variables:**
     - `PORT`: 5000 (auto-set by Render)

4. **Deploy:**
   - Click "Create Web Service"
   - Wait for build to complete (~5-10 minutes)
   - Your app will be live at: `https://your-app-name.onrender.com`

### Notes:
- First deploy may take longer (installing dependencies)
- Free tier spins down after 15 minutes of inactivity
- Next request may take 30-60 seconds to wake up

---

## 🚂 Option 2: Railway (Most Flexible)

**Free Tier:** $5 credit/month (usually enough for small apps)

### Steps:

1. **Create Account:**
   - Go to https://railway.app
   - Sign up with GitHub

2. **Create New Project:**
   - Click "New Project"
   - Select "Deploy from GitHub repo"
   - Choose this repository

3. **Configure:**
   - Railway will auto-detect the Dockerfile
   - Or use the `railway.json` config file
   - Add environment variable: `PORT=5000`

4. **Deploy:**
   - Railway will build and deploy automatically
   - Your app will be live at: `https://your-app-name.up.railway.app`

### Notes:
- Uses Docker (more control)
- Better for apps with binaries
- $5 credit usually covers small apps

---

## ✈️ Option 3: Fly.io (Good for Binaries)

**Free Tier:** 3 shared VMs, 3GB storage

### Steps:

1. **Install Fly CLI:**
   ```bash
   curl -L https://fly.io/install.sh | sh
   ```

2. **Login:**
   ```bash
   fly auth login
   ```

3. **Create App:**
   ```bash
   fly launch
   ```
   - Follow prompts
   - Select region closest to you

4. **Deploy:**
   ```bash
   fly deploy
   ```

5. **Open:**
   ```bash
   fly open
   ```

### Notes:
- Good for Docker-based deployments
- Global edge network
- More complex setup

---

## 🐍 Option 4: PythonAnywhere (Simplest, but Limited)

**Free Tier:** Limited CPU time, single web app

### Steps:

1. **Create Account:**
   - Go to https://www.pythonanywhere.com
   - Sign up for free account

2. **Upload Files:**
   - Use Files tab to upload all project files
   - Upload via Git: `git clone https://github.com/your-repo.git`

3. **Install Dependencies:**
   - Open Bash console
   - Run: `pip3.10 install --user flask flask-cors`

4. **Compile C++:**
   - In Bash console:
     ```bash
     g++ -std=c++11 -pthread -Wall -Wextra -o neural_network *.cpp
     ```

5. **Configure Web App:**
   - Go to Web tab
   - Click "Add a new web app"
   - Select Flask
   - Point to your `app.py`
   - Set working directory to project folder

6. **Reload:**
   - Click "Reload" button
   - Your app: `https://yourusername.pythonanywhere.com`

### Notes:
- **Limitation:** Free tier has limited CPU time
- May not work well with subprocess execution
- Good for testing, not production

---

## 📋 Pre-Deployment Checklist

Before deploying, ensure:

- [ ] All files are committed to Git
- [ ] `requirements.txt` is up to date
- [ ] `input.txt` exists (or will be generated)
- [ ] No hardcoded local paths in code
- [ ] Port is configurable (uses `PORT` env var or defaults to 5000)

---

## 🔧 Environment Variables

Set these in your hosting platform:

- `PORT`: Port number (usually auto-set by platform)
- `FLASK_ENV`: `production` (for production)
- `FLASK_DEBUG`: `False` (for production)

---

## 🐛 Troubleshooting

### Build Fails:
- Check that `g++` and `make` are available
- Verify all `.cpp` and `.h` files are present
- Check Makefile syntax

### App Crashes:
- Check logs in hosting platform dashboard
- Verify `neural_network` executable exists and is executable
- Check file permissions
- Verify `input.txt` exists

### Port Issues:
- Most platforms set `PORT` automatically
- Update `app.py` to use: `port = int(os.environ.get('PORT', 5000))`

---

## 💡 Recommended: Render

For this project, **Render** is recommended because:
- ✅ Easiest setup
- ✅ Free tier is generous
- ✅ Supports C++ compilation
- ✅ Good documentation
- ✅ Auto-deploys on Git push

---

## 📝 Quick Start (Render)

1. Push code to GitHub
2. Connect GitHub to Render
3. Select repository
4. Use these settings:
   - **Build:** `apt-get update && apt-get install -y g++ make && make clean && make`
   - **Start:** `pip install -r requirements.txt && python app.py`
5. Deploy!

Your app will be live in ~10 minutes! 🎉

