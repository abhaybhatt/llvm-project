# Fix: New Theme Not Showing

## Issue
The green/black theme is not appearing in the browser.

## Solution

### Step 1: Hard Refresh Browser
The browser might be caching the old CSS. Do a **hard refresh**:

**Chrome/Edge (Linux):**
- Press `Ctrl + Shift + R`
- Or `Ctrl + F5`

**Firefox (Linux):**
- Press `Ctrl + Shift + R`
- Or `Ctrl + F5`

### Step 2: Clear Browser Cache
If hard refresh doesn't work:

1. Open DevTools (F12)
2. Right-click the refresh button
3. Select "Empty Cache and Hard Reload"

### Step 3: Check Dev Server
Make sure dev server is running:
```bash
cd /home/isagi/isagi/llvm/llvm-project/simplerisc-simulator
npm run dev
```

Current server: **http://localhost:5174/**

### Step 4: Force Rebuild
If still not working, rebuild:

```bash
# Stop the dev server (Ctrl+C)
# Then:
rm -rf node_modules/.vite
npm run dev
```

### Step 5: Check Browser Console
1. Open browser console (F12)
2. Go to Network tab
3. Reload page
4. Check if CSS files are loading
5. Look for any errors

## What Should You See

After hard refresh, you should see:
- ✅ Black background (not gray)
- ✅ Green text (not blue/white)
- ✅ Green borders (not gray)
- ✅ Arrow (→) on current line
- ✅ Bigger code editor (600px)

## Quick Test

Open: **http://localhost:5174/**

Then press: **Ctrl + Shift + R** (hard refresh)

The theme should immediately change to green/black!

---

**Most likely cause: Browser cache**
**Solution: Hard refresh (Ctrl + Shift + R)**
