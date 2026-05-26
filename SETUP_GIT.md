# Setup GitHub for Catty8PoolBilliard — Step-by-Step

This guide walks through pushing the project to a **new GitHub repository** for the first time, plus the day-to-day push/pull workflow.

---

## 0. Pre-flight check

**Project size matters.** Unreal projects are huge:

| Folder | Size | Tracked by git? |
| --- | --- | --- |
| `Source/`, `Config/` | ~500 KB | YES — normal |
| `Content/` (incl. ImportedAssets) | ~250 MB | YES — via **Git LFS** |
| `Intermediate/`, `Saved/`, `Binaries/`, `DerivedDataCache/` | ~10 GB | NO — gitignored |

**GitHub free tier:** unlimited public repo storage for normal git; **1 GB Git LFS storage + 1 GB bandwidth/month** for LFS. Your `Content/` is ~250 MB, fits, but watch for bloat (every .uasset re-save counts as a new LFS blob).

---

## 1. Install Git + Git LFS on Windows

If you don't have them:

```cmd
winget install --id Git.Git -e --source winget
winget install --id GitHub.GitLFS -e --source winget
```

Verify in a fresh terminal:

```cmd
git --version
git lfs --version
```

Run once per user account:

```cmd
git lfs install
```

---

## 2. Configure your git identity

```cmd
git config --global user.name "Albert Kristadeo"
git config --global user.email "albertkristadeo02@gmail.com"
```

(Use the same email registered to your GitHub account so commits attribute correctly.)

---

## 3. Create the empty GitHub repository

1. Go to <https://github.com/new>
2. **Owner**: your username · **Repository name**: `Catty8PoolBilliard`
3. **Description**: "UE 5.7 — 8-ball pool with AI cat chaos"
4. **Private** (recommended) or Public — your call.
5. **DO NOT** check "Add a README", "Add .gitignore", or "Choose a license" — we have those already.
6. Click **Create repository**.
7. Copy the HTTPS URL: `https://github.com/<username>/Catty8PoolBilliard.git`

---

## 4. Initialise the local repo + first commit

Open **PowerShell** or **CMD** in the project root (`D:\Project\Game\Catty8PoolBilliard`):

```cmd
cd /d D:\Project\Game\Catty8PoolBilliard

REM Sanity check — these 3 files MUST exist before init.
dir .gitignore .gitattributes README.md

REM Initialise repo
git init -b main
git lfs install --local

REM Verify LFS picks up tracked extensions
git lfs track

REM Stage everything (respects .gitignore)
git add .

REM First commit
git commit -m "Initial commit: Catty8PoolBilliard UE 5.7 project"
```

If `git add .` is slow, that's normal — it's hashing ~250 MB of .uasset for LFS upload.

---

## 5. Link to GitHub + first push

```cmd
git remote add origin https://github.com/<username>/Catty8PoolBilliard.git
git push -u origin main
```

You'll be prompted for credentials. Use a **Personal Access Token** (PAT), not your password:

- Generate at <https://github.com/settings/tokens> → "Generate new token (classic)" → check `repo` scope → copy the token.
- Paste it as the password when git asks.
- Windows Credential Manager will cache it.

The first push uploads ~250 MB of LFS objects — expect a few minutes on a normal connection.

---

## 6. Verify on GitHub

Visit `https://github.com/<username>/Catty8PoolBilliard`:

- README should render on the front page.
- Browse to `Content/ImportedAssets/Billiard/8ball/StaticMeshes/Ball.uasset` — should show "Stored with Git LFS" with file size.
- Check **Settings → General → Storage** to see your LFS usage.

---

## 7. Day-to-day workflow

**Before starting work:**
```cmd
git pull
```

**After making changes:**
```cmd
git status                                 # see what changed
git add <specific files>                   # or: git add .
git commit -m "Phase K: add laser sights"
git push
```

**Working with a teammate:**
```cmd
git pull                                   # get their changes
git add . && git commit -m "..."           # commit yours
git push                                   # send to GitHub
```

If `git pull` shows merge conflicts on a `.uasset` file, those can't be merged textually. Options:
- Coordinate so only one person edits a given .uasset at a time
- Use `git checkout --theirs path/to/file.uasset` (take their version) or `--ours` (keep yours)
- Then re-import / re-tune in UE Editor, commit again

---

## 8. .gitignore / .gitattributes already configured

You don't need to write these — they're in the repo. Highlights:

**`.gitignore`** blocks:
- `Intermediate/`, `Saved/`, `Binaries/`, `DerivedDataCache/`, `Build/`
- `.vs/`, `.idea/`, `*.sln`, `*.suo`, `*.user` (IDE artefacts)
- `Cooked/`, `Shipping/`, `*.dmp`, `*.log`

**`.gitattributes`** tracks via LFS:
- `*.uasset`, `*.umap` (UE assets / levels)
- `*.glb`, `*.fbx`, `*.png`, `*.jpg`, `*.tga`, `*.psd`, `*.exr` (raw assets)
- `*.wav`, `*.mp3`, `*.ogg` (audio)
- `*.mp4`, `*.gif`, `*.zip` (misc binaries)

---

## 9. Troubleshooting

**"LFS quota exceeded"** — GitHub free tier is 1 GB. Either:
- Buy a Data Pack: $5/mo for 50 GB storage + 50 GB bandwidth
- Move LFS to a self-hosted server / external storage
- Reduce asset count / texture resolution

**`git push` hangs at "Pre-push hook"** — first LFS push is slow because it's uploading the binary blobs. Let it run, even if no progress bar updates for a minute.

**"Repository over 100 MB"** — means a .uasset slipped through without LFS. Run:
```cmd
git lfs migrate import --include="*.uasset,*.umap"
git push --force
```
(only force-push if no one has pulled yet.)

**Wrong line endings in C++ files** — `.gitattributes` already sets `eol=lf` for `*.cpp`/`*.h`. If you see mixed CRLF/LF, run:
```cmd
git add --renormalize .
git commit -m "Normalise line endings"
```

**Need to undo last commit (not pushed yet):**
```cmd
git reset --soft HEAD~1
```

**Forgot to add a file to last commit:**
```cmd
git add forgotten-file.cpp
git commit --amend --no-edit
```

---

## 10. Optional: GitHub Actions / CI

If later you want auto-build on push:

`.github/workflows/build.yml` can call RunUAT.bat — but UE builds need a GitHub Actions runner with UE installed (self-hosted, since GitHub-hosted runners don't ship UE). Out of scope for now; mention if you want to set this up.

---

## Done

After step 6 you have a working GitHub repo with:
- Source code under normal git
- Assets under Git LFS
- Branch protection & PRs available
- Cloneable from any machine with UE 5.7 + Git + Git LFS installed
