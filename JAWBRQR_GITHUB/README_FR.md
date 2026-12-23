# JAWBRQR — obtenir ton .exe Windows (GitHub Actions)

Ce dossier contient le code v2.1.3 du synthé + un workflow GitHub Actions
qui le compile sur les serveurs Windows de GitHub (MSVC, l'outil officiel
supporté par JUCE). Tu n'as **rien à installer** : tu téléverses, tu attends,
tu télécharges l'exe prêt à double-cliquer.

## Étapes (une seule fois, ~10 minutes)

1. **Extrais** le zip téléchargé (`JAWBRQR_GITHUB.zip`) sur ton PC.
2. Va sur **github.com** → bouton **+** (en haut à droite) → **New repository**.
   - Nom : `jawbrqr` (peu importe)
   - Laisse tout le reste par défaut, **ne coche rien** (pas de README).
   - Clique **Create repository**.
3. Sur la page du dépôt vide, clique le lien **« uploading an existing file »**.
4. **Glisse-dépose le CONTENU du dossier extrait** dans la fenêtre
   (tous les fichiers et dossiers d'un coup : `CMakeLists.txt`, `Source/`,
   `.github/`, `cmake/`, `BUILD_WINDOWS.ps1`, etc.).
   GitHub garde l'arborescence des dossiers.
5. Clique le bouton vert **Commit changes**.
6. En haut de la page du dépôt, ouvre l'onglet **Actions**.
   Le build démarre automatiquement (10-20 minutes en général).
7. Quand le build est **vert** ✓, clique dessus, puis en bas de la page,
   section **Artifacts**, télécharge **JAWBRQR-Windows**.
8. Extrais le zip téléchargé → tu trouves :
   - `Standalone/JAWBRQR.exe` → **double-clic, ça part** 🎉
   - `VST3/JAWBRQR.vst3` → le plugin pour ta DAW (à copier dans ton dossier VST3).

## Rebuilder plus tard

À chaque fois que tu modifies le code et que tu le téléverses (bouton
pencil / « Add file » → « Upload files »), GitHub recompile tout seul.
Même chose : onglet Actions → télécharge l'artefact.

## Alternative : build local avec Visual Studio

Tu as déjà Visual Studio, donc tu peux aussi compiler sur ton PC :

1. Télécharge JUCE 8.0.6 depuis juce.com (ou `git clone` le dépôt
   juce-framework/JUCE, branche/tag `8.0.6`) et extrais-le quelque part,
   par exemple `C:\JUCE-8.0.6`.
2. Ouvre PowerShell dans le dossier du projet et lance :

   ```powershell
   .\BUILD_WINDOWS.ps1
   ```

   (le script configure avec CMake et compile en Release)
3. L'exe se retrouve dans `build\JAWBRQR_artefacts\Release\Standalone\JAWBRQR.exe`.

Ou manuellement :

```powershell
cmake -S . -B build -DJUCE_DIR=C:\JUCE-8.0.6 -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Contenu du projet

- `Source/` — tout le code du synthé (DSP, UI, mascotte, presets)
- `CMakeLists.txt` — configuration du build (JUCE, cibles Standalone + VST3)
- `cmake/toolchain-mingw.cmake` — cross-compilation Linux→Windows (optionnel)
- `BUILD_WINDOWS.ps1` — script de build local Windows
- `.github/workflows/build.yml` — le build automatique GitHub Actions
