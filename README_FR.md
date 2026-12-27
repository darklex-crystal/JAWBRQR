# JAWBRQR — Lex Edition 2.2

Synthétiseur de basses brutal : VST3 et application Windows autonome. Version de nettoyage.

## Banque d'usine : 20 sons, pas 128 variations

| Famille | Sons |
| --- | --- |
| Foundation | Deep Core (sub sine), Clean 808 (chute de pitch), Rubber Soul (PWM), Old Voltage (analogique) |
| Motion | Acid Injection (résonance), Wobble King (LFO), Rolling Stone (psy), Electric Funk (arp) |
| Texture | Classic Reese (battements stéréo), Neural Damage (growl), Alien Language (FM), Scrap Metal (ring/noise) |
| Digital | Arcade Bass (chip), Laser Tom (pitch sweep), Glass Pluck (poly), Dead Planet (pad) |
| Impact | Deep Kick, Noise Snare |
| Signature | JAWBRQR (wavefold), The Last Boss (mutant phaser) |

Les presets partent d'une initialisation complète. Aucun hasard ni simple incrément de distorsion pour fabriquer des variantes. Ceux qui utilisent l'arpégiateur sont explicitement indiqués. Tous se jouent au clavier, sans dépendre d'un pattern utilisateur.

## Contrôles

- **MOD** : X et Y sont désormais deux sources distinctes (bipolaires, neutres au centre). Dans la matrice, choisissez la source, la destination et la profondeur. Les trois routes de performance (X, Y, mod wheel) sont préconfigurées dans chaque preset.
- **Mod wheel** : molette interne ou MIDI CC1. Sa destination active est affichée dans le bandeau, et peut être changée dans MOD. Les quatre macros ont une affectation par défaut.
- **Enveloppes** : les trois ADSR pilotent maintenant le moteur. Le filtre B reçoit réellement le signal du filtre A en série et inversement ; LP24 dispose de deux étages distincts.
- **FX** : JAW MIX mélange le signal traité et sec, BYPASS ALL FX contourne le traitement et le sidechain, le limiteur reste actif après le gain de sortie. L'EQ et la distorsion ont des états gauche/droite indépendants.
- **ARP/SEQ** : latch, accord mémoire, sustain MIDI, ratchets espacés dans le temps et arrêt des notes. Les boutons d'effets aléatoires et Freeze ont été retirés. Le séquenceur conserve les quatre patterns.
- **Design** : palette de la mascotte (prune, violet, jaune et accents lime), sans choix de thèmes disparates. Sections aplaties, contrôles SUB/NOISE auparavant masqués repositionnés, mascotte inchangée.

**Important :** les paramètres existants (IDs) restent présents pour conserver les sauvegardes et l'automation. Les programmes d'usine ont changé de nombre et d'ordre ; une ancienne session qui ne sauvegarde qu'un numéro de programme peut choisir un autre son. Les sessions VST qui sauvegardent l'état des paramètres conservent leurs réglages. L'ancienne version reste dans l'historique Git.

### Vérification automatique

Tests hors ligne, à partir du moteur réel, sans JUCE :

```bash
g++ -std=c++17 -O2 Tests/preset_tour.cpp -o /tmp/preset_tour && /tmp/preset_tour
g++ -std=c++17 -O2 Tests/control_regression.cpp -o /tmp/control_regression && /tmp/control_regression
g++ -std=c++17 -O2 Tests/seq_standalone_test.cpp -o /tmp/seq_test && /tmp/seq_test
```

La régression compare le signal rendu avec et sans mouvement de molette et de chacun des deux axes pour chaque preset, cherche les profils spectraux/temporels trop proches après normalisation, vérifie les enveloppes, le mélange JAW et les accords. Ce sont des mesures objectives, non un avis d'écoute humaine. La matrice globale utilise la voix active la plus récemment déclenchée pour vélocité, keytrack et enveloppes (elle n'est pas une matrice polyphonique par voix). Une destination d'effet ne change le son que si l'effet concerné est actif. Les modes ECO/NORMAL/HIGH/ULTRA règlent les plafonds de voix et le nombre d'étapes de traitement non linéaire ; ils ne promettent pas un suréchantillonnage complet du moteur.

## Compilation Windows

GitHub Actions compile avec MSVC et JUCE 8.0.6. Ouvrir [Actions](https://github.com/darklex-crystal/JAWBRQR/actions), choisir le build réussi correspondant à la branche, puis télécharger l'artefact **JAWBRQR-Windows** :
- `Standalone/JAWBRQR.exe`
- `VST3/JAWBRQR.vst3`

Compilation locale : installer Visual Studio, CMake et JUCE 8.0.6, puis lancer `BUILD_WINDOWS.ps1` ou :

```powershell
cmake -S . -B build -DJUCE_DIR=C:\\JUCE-8.0.6 -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Le dossier doublon JAWBRQR_GITHUB n'est plus nécessaire : le workflow construit le projet à la racine.
