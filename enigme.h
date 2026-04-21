#ifndef ENIGME_H
#define ENIGME_H
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <stdbool.h>

/* Fenêtre */
#define WINDOW_W        700
#define WINDOW_H        560
#define FPS             60

/* Puzzle affiché */
#define PUZZLE_X        10
#define PUZZLE_Y        10
#define PUZZLE_W        500
#define PUZZLE_H        500

/* Trou puzzle 1 */
#define HOLE1_REL_X     165
#define HOLE1_REL_Y     334
#define HOLE1_REL_W     166
#define HOLE1_REL_H     164

/* Trou puzzle 2 */
#define HOLE2_REL_X     167
#define HOLE2_REL_Y     1
#define HOLE2_REL_W     164
#define HOLE2_REL_H     162

/* Trou puzzle 3 */
#define HOLE3_REL_X     335
#define HOLE3_REL_Y     336
#define HOLE3_REL_W     161
#define HOLE3_REL_H     162

/* Trou puzzle 4 */
#define HOLE4_REL_X     1
#define HOLE4_REL_Y     1
#define HOLE4_REL_W     162
#define HOLE4_REL_H     162

/* Trou puzzle 5 */
#define HOLE5_REL_X     167
#define HOLE5_REL_Y     161
#define HOLE5_REL_W     162
#define HOLE5_REL_H     162

/* Propositions */
#define NB_PROPS        3
#define PROP_W          186
#define PROP_H          185
#define PROP_START_X    530
#define PROP_START_Y    10
#define PROP_GAP_Y      170

/* Chronomètre */
#define TIMER_DURATION  30
#define TIMER_BAR_X     10
#define TIMER_BAR_Y     522
#define TIMER_BAR_W     680
#define TIMER_BAR_H     20

/* Tolérance drop */
#define DROP_TOLERANCE  80

/* Nombre de niveaux */
#define NB_LEVELS       5

typedef enum { STATE_PLAYING, STATE_SUCCESS, STATE_FAILURE } GameState;

typedef struct {
    SDL_Texture *tex;
    SDL_Rect     dst;
    int          home_x, home_y;
    bool         dragging;
    int          drag_ox, drag_oy;
    bool         correct;
} Piece;

typedef struct {
    /* Textures puzzles */
    SDL_Texture *tex_puzzle[NB_LEVELS];
    SDL_Texture *tex_succes;
    SDL_Texture *tex_echec;

    /* Propositions par niveau */
    SDL_Texture *prop_tex[NB_LEVELS][NB_PROPS];
    SDL_Texture *correct_tex[NB_LEVELS];  /* bonne pièce par niveau */

    /* Trous par niveau */
    SDL_Rect     hole[NB_LEVELS];

    /* État courant */
    int          level;           /* num du niveau actuel */
    Piece        props[NB_PROPS];
    int          dragged;
    SDL_Rect     hole_dst;

    Uint32       start_ticks;
    float        time_left;
    bool         timer_running;

    GameState    state;
    float        roto_angle;
    float        roto_scale;
    float        roto_dir;

    SDL_Window   *window;
    SDL_Renderer *renderer;

    /* Sons */
    Mix_Chunk   *snd_pick_up;
    Mix_Chunk   *snd_drop_wrong;
    Mix_Chunk   *snd_success;
    Mix_Chunk   *snd_failure;
    Mix_Chunk   *snd_tick;
    Uint32       last_tick_ticks;
} Enigme;

bool enigme_init         (Enigme *e);
void enigme_free         (Enigme *e);
bool enigme_load_assets  (Enigme *e);
void enigme_start_level  (Enigme *e, int level);
void enigme_randomize    (Enigme *e);
void enigme_handle_event (Enigme *e, SDL_Event *ev);
void enigme_update       (Enigme *e);
void enigme_render       (Enigme *e);

#endif
