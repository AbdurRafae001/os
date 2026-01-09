# 🚀 Quick Deploy Guide

## Recommended: Render.com (Easiest & Free)

### Step 1: Push to GitHub
```bash
git add .
git commit -m "Ready for deployment"
git push origin main
```

### Step 2: Deploy on Render
1. Go to https://render.com
2. Sign up with GitHub
3. Click "New +" → "Web Service"
4. Connect your repository
5. Use these settings:
   - **Name:** neural-network-frontend
   - **Environment:** Python 3
   - **Build Command:**
     ```bash
     apt-get update && apt-get install -y g++ make && make clean && make && python3 -m venv venv && venv/bin/pip install -r requirements.txt
     ```
   - **Start Command:**
     ```bash
     venv/bin/python app.py
     ```
6. Click "Create Web Service"
7. Wait ~10 minutes for first deploy
8. Your app is live! 🎉

**Your URL:** `https://neural-network-frontend.onrender.com` (or your chosen name)

---

## Alternative: Railway.app

1. Go to https://railway.app
2. Sign up with GitHub
3. "New Project" → "Deploy from GitHub"
4. Select your repo
5. Railway auto-detects Dockerfile
6. Deploy! (Uses $5/month free credit)

---

## What Was Added

✅ `render.yaml` - Render configuration  
✅ `Dockerfile` - Docker config for Railway/Fly.io  
✅ `railway.json` - Railway configuration  
✅ `.dockerignore` - Docker ignore file  
✅ Updated `app.py` - Uses PORT env variable  
✅ `DEPLOYMENT.md` - Full deployment guide  

---

## Notes

- **Render:** Free tier spins down after 15 min inactivity (wakes up on next request)
- **Railway:** $5/month credit (usually enough for small apps)
- **First deploy:** Takes 5-10 minutes (installing dependencies)
- **Subsequent deploys:** Faster (~2-3 minutes)

---

## Troubleshooting

**Build fails?**
- Check Render logs
- Verify all `.cpp` files are in repo
- Make sure `Makefile` is present

**App crashes?**
- Check that `neural_network` executable exists
- Verify `input.txt` is present
- Check Render logs for errors

**Port issues?**
- Render sets PORT automatically
- App now uses `PORT` env variable

---

**Ready to deploy?** Push to GitHub and follow Render steps above! 🚀

