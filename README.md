# 🏜️ Puzzle Dune

Jeu de puzzle interactif thème Dune/Désert développé en C avec SDL2.

## Fonctionnalités

- Affichage du puzzle avec une pièce manquante (zone sombre)
- 3 images propositions affichées à droite
- Génération aléatoire de la bonne pièce à chaque partie
- Résolution par drag & drop (souris) avec snap automatique
- Chronomètre animé (barre colorée : vert → orange → rouge)
- Messages SUCCES / ECHEC avec animation rotozoom
- Rejouer : clic ou touche R

## Structure du projet

```
puzzle_dune/
├── main.c          ← point d'entrée, boucle principale
├── enigme.c        ← toute la logique du jeu
├── enigme.h        ← structures, constantes, prototypes
├── Makefile        ← compilation simplifiée
└── assets/
    ├── puzzle.png  ← image principale avec trou
    ├── prop1.png   ← proposition 1
    ├── prop2.png   ← proposition 2
    ├── prop3.png   ← proposition 3
    ├── succes.png  ← bannière SUCCES
    └── echec.png   ← bannière ECHEC
```

## Dépendances

```bash
# Ubuntu / Debian
sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev

# Fedora
sudo dnf install SDL2-devel SDL2_image-devel SDL2_ttf-devel

# macOS (Homebrew)
brew install sdl2 sdl2_image sdl2_ttf
```

## Compilation & lancement

```bash
make        # compiler
make run    # compiler + lancer directement
make clean  # supprimer le binaire
```

Ou manuellement :

```bash
gcc main.c enigme.c -o puzzle $(sdl2-config --cflags --libs) -lSDL2_image -lSDL2_ttf -lm
./puzzle
```

## Contrôles

| Action | Contrôle |
|--------|----------|
| Déplacer une pièce | Clic gauche + glisser |
| Déposer sur le trou | Relâcher le clic |
| Rejouer | Touche R ou clic après résultat |
| Quitter | Touche Échap |

## Paramètres personnalisables (enigme.h)

| Constante | Valeur | Description |
|-----------|--------|-------------|
| `TIMER_DURATION` | 30 | Durée du chrono (secondes) |
| `DROP_TOLERANCE` | 40 | Tolérance du drop (pixels) |
| `PROP_W / PROP_H` | 160 | Taille des propositions |
| `HOLE_REL_X/Y/W/H` | voir .h | Position/taille du trou dans le puzzle |
