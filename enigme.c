#include "enigme.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

/* Helpers */

static SDL_Texture *load_tex(SDL_Renderer *r, const char *path)
{
    SDL_Surface *s = IMG_Load(path);
    if (!s) { fprintf(stderr, "IMG_Load: %s\n", IMG_GetError()); return NULL; }
    SDL_Texture *t = SDL_CreateTextureFromSurface(r, s);
    SDL_FreeSurface(s);
    return t;
}

static bool rect_contains(SDL_Rect rect, int x, int y)
{
    return x >= rect.x && x < rect.x + rect.w &&
           y >= rect.y && y < rect.y + rect.h;
}

static bool drop_valid(Enigme *e, Piece *p)
{
    int cx = p->dst.x + p->dst.w / 2;
    int cy = p->dst.y + p->dst.h / 2;
    SDL_Rect zone = {
        e->hole_dst.x - DROP_TOLERANCE,
        e->hole_dst.y - DROP_TOLERANCE,
        e->hole_dst.w + DROP_TOLERANCE * 2,
        e->hole_dst.h + DROP_TOLERANCE * 2
    };
    return rect_contains(zone, cx, cy);
}

/* Init / Free */

bool enigme_init(Enigme *e)
{
    srand((unsigned)time(NULL));
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_AUDIO) != 0) return false;
    if (!(IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG) & (IMG_INIT_PNG | IMG_INIT_JPG))) return false;
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 1, 1024) < 0) {
        fprintf(stderr, "Mix_OpenAudio: %s\n", Mix_GetError());
        /* non fatal — on continue sans son */
    }

    e->window = SDL_CreateWindow("Enigme Puzzle – Dune",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_W, WINDOW_H, SDL_WINDOW_SHOWN);
    if (!e->window) return false;

    e->renderer = SDL_CreateRenderer(e->window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!e->renderer) return false;

    /* Zones trous pré-calculées */
    e->hole[0] = (SDL_Rect){ PUZZLE_X + HOLE1_REL_X, PUZZLE_Y + HOLE1_REL_Y, HOLE1_REL_W, HOLE1_REL_H };
    e->hole[1] = (SDL_Rect){ PUZZLE_X + HOLE2_REL_X, PUZZLE_Y + HOLE2_REL_Y, HOLE2_REL_W, HOLE2_REL_H };
    e->hole[2] = (SDL_Rect){ PUZZLE_X + HOLE3_REL_X, PUZZLE_Y + HOLE3_REL_Y, HOLE3_REL_W, HOLE3_REL_H };
    e->hole[3] = (SDL_Rect){ PUZZLE_X + HOLE4_REL_X, PUZZLE_Y + HOLE4_REL_Y, HOLE4_REL_W, HOLE4_REL_H };
    e->hole[4] = (SDL_Rect){ PUZZLE_X + HOLE5_REL_X, PUZZLE_Y + HOLE5_REL_Y, HOLE5_REL_W, HOLE5_REL_H };

    e->dragged = -1;
    e->level   = 0;
    return true;
}

void enigme_free(Enigme *e)
{
    Mix_FreeChunk(e->snd_pick_up);
    Mix_FreeChunk(e->snd_drop_wrong);
    Mix_FreeChunk(e->snd_success);
    Mix_FreeChunk(e->snd_failure);
    Mix_FreeChunk(e->snd_tick);
    Mix_CloseAudio();

    for (int l = 0; l < NB_LEVELS; l++) {
        if (e->tex_puzzle[l]) SDL_DestroyTexture(e->tex_puzzle[l]);
        for (int i = 0; i < NB_PROPS; i++)
            if (e->prop_tex[l][i]) SDL_DestroyTexture(e->prop_tex[l][i]);
    }
    if (e->tex_succes) SDL_DestroyTexture(e->tex_succes);
    if (e->tex_echec)  SDL_DestroyTexture(e->tex_echec);
    if (e->renderer)   SDL_DestroyRenderer(e->renderer);
    if (e->window)     SDL_DestroyWindow(e->window);
    IMG_Quit();
    SDL_Quit();
}

/* Chargement assets */

bool enigme_load_assets(Enigme *e)
{
    /* Puzzle 1 */
    e->tex_puzzle[0] = load_tex(e->renderer, "assets/puzzle.png");
    e->prop_tex[0][0] = load_tex(e->renderer, "assets/prop1.png");
    e->prop_tex[0][1] = load_tex(e->renderer, "assets/prop2.png");
    e->prop_tex[0][2] = load_tex(e->renderer, "assets/prop3.png");
    e->correct_tex[0] = e->prop_tex[0][0];   /* bonne pièce niveau 1 */

    /* Puzzle 2 */
    e->tex_puzzle[1] = load_tex(e->renderer, "assets/puzzle2.png");
    e->prop_tex[1][0] = load_tex(e->renderer, "assets/prop2_1.png");
    e->prop_tex[1][1] = load_tex(e->renderer, "assets/prop2_2.png");
    e->prop_tex[1][2] = load_tex(e->renderer, "assets/prop2_3.png");
    e->correct_tex[1] = e->prop_tex[1][0];

    /* Puzzle 3 */
    e->tex_puzzle[2] = load_tex(e->renderer, "assets/puzzle3.png");
    e->prop_tex[2][0] = load_tex(e->renderer, "assets/prop3_1.png");
    e->prop_tex[2][1] = load_tex(e->renderer, "assets/prop3_2.png");
    e->prop_tex[2][2] = load_tex(e->renderer, "assets/prop3_3.png");
    e->correct_tex[2] = e->prop_tex[2][0];   /* bonne pièce niveau 2 */

    /* Puzzle 4 */
    e->tex_puzzle[3] = load_tex(e->renderer, "assets/puzzle4.png");
    e->prop_tex[3][0] = load_tex(e->renderer, "assets/prop4_1.png");
    e->prop_tex[3][1] = load_tex(e->renderer, "assets/prop4_2.png");
    e->prop_tex[3][2] = load_tex(e->renderer, "assets/prop4_3.png");
    e->correct_tex[3] = e->prop_tex[3][0];   /* bonne pièce niveau 4 */

    /* Puzzle 5 */
    e->tex_puzzle[4] = load_tex(e->renderer, "assets/puzzle5.png");
    e->prop_tex[4][0] = load_tex(e->renderer, "assets/prop5_1.png");
    e->prop_tex[4][1] = load_tex(e->renderer, "assets/prop5_2.png");
    e->prop_tex[4][2] = load_tex(e->renderer, "assets/prop5_3.png");
    e->correct_tex[4] = e->prop_tex[4][0];   /* bonne pièce niveau 5 */

    /* Vérification */
    for (int l = 0; l < NB_LEVELS; l++) {
        if (!e->tex_puzzle[l]) return false;
        for (int i = 0; i < NB_PROPS; i++)
            if (!e->prop_tex[l][i]) return false;
    }

    e->tex_succes = load_tex(e->renderer, "assets/succes.png");
    e->tex_echec  = load_tex(e->renderer, "assets/echec.png");

    /* Sons */
    e->snd_pick_up    = Mix_LoadWAV("assets/pick_up.wav");
    e->snd_drop_wrong = Mix_LoadWAV("assets/drop_wrong.wav");
    e->snd_success    = Mix_LoadWAV("assets/success.wav");
    e->snd_failure    = Mix_LoadWAV("assets/failure.wav");
    e->snd_tick       = Mix_LoadWAV("assets/tick.wav");

    return true;
}

/* Démarrer un niveau */

void enigme_start_level(Enigme *e, int level)
{
    e->level    = level;
    e->hole_dst = e->hole[level];

    /* Copier les textures du niveau dans props[] */
    for (int i = 0; i < NB_PROPS; i++) {
        e->props[i].tex      = e->prop_tex[level][i];
        e->props[i].home_x   = PROP_START_X;
        e->props[i].home_y   = PROP_START_Y + i * PROP_GAP_Y;
        e->props[i].dst      = (SDL_Rect){ e->props[i].home_x, e->props[i].home_y, PROP_W, PROP_H };
        e->props[i].dragging = false;
        e->props[i].correct  = false;
    }

    enigme_randomize(e);
}

/* Randomize (shuffle) */

void enigme_randomize(Enigme *e)
{
    /* Shuffle */
    SDL_Texture *textures[NB_PROPS];
    for (int i = 0; i < NB_PROPS; i++) textures[i] = e->prop_tex[e->level][i];
    for (int i = NB_PROPS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        SDL_Texture *tmp = textures[i]; textures[i] = textures[j]; textures[j] = tmp;
    }
œ
    for (int i = 0; i < NB_PROPS; i++) {
        e->props[i].tex      = textures[i];
        e->props[i].correct  = (textures[i] == e->correct_tex[e->level]);
        e->props[i].dst      = (SDL_Rect){ e->props[i].home_x, e->props[i].home_y, PROP_W, PROP_H };
        e->props[i].dragging = false;
    }

    e->dragged       = -1;
    e->start_ticks   = SDL_GetTicks();
    e->time_left     = (float)TIMER_DURATION;
    e->timer_running = true;
    e->state         = STATE_PLAYING;
    e->roto_angle    = 0.0f;
    e->roto_scale    = 1.0f;
    e->roto_dir      = 1.0f;
    e->last_tick_ticks = SDL_GetTicks();
}

/* Événements */

void enigme_handle_event(Enigme *e, SDL_Event *ev)
{
    if (e->state != STATE_PLAYING) return;

    if (ev->type == SDL_MOUSEBUTTONDOWN && ev->button.button == SDL_BUTTON_LEFT) {
        int mx = ev->button.x, my = ev->button.y;
        for (int i = NB_PROPS - 1; i >= 0; i--) {
            if (rect_contains(e->props[i].dst, mx, my)) {
                e->dragged = i;
                e->props[i].dragging = true;
                e->props[i].drag_ox  = mx - e->props[i].dst.x;
                e->props[i].drag_oy  = my - e->props[i].dst.y;
                if (e->snd_pick_up) Mix_PlayChannel(-1, e->snd_pick_up, 0);
                break;
            }
        }
    }
    else if (ev->type == SDL_MOUSEMOTION && e->dragged >= 0) {
        e->props[e->dragged].dst.x = ev->motion.x - e->props[e->dragged].drag_ox;
        e->props[e->dragged].dst.y = ev->motion.y - e->props[e->dragged].drag_oy;
    }
    else if (ev->type == SDL_MOUSEBUTTONUP && ev->button.button == SDL_BUTTON_LEFT && e->dragged >= 0) {
        Piece *p = &e->props[e->dragged];
        p->dragging = false;

        if (drop_valid(e, p)) {
            if (p->correct) {
                p->dst = e->hole_dst;
                e->state = STATE_SUCCESS;
                if (e->snd_success) Mix_PlayChannel(-1, e->snd_success, 0);
            } else {
                e->state = STATE_FAILURE;
                p->dst.x = p->home_x;
                p->dst.y = p->home_y;
                if (e->snd_failure) Mix_PlayChannel(-1, e->snd_failure, 0);
            }
            e->timer_running = false;
        } else {
            if (e->snd_drop_wrong) Mix_PlayChannel(-1, e->snd_drop_wrong, 0);
            p->dst.x = p->home_x;
            p->dst.y = p->home_y;
        }
        e->dragged = -1;
    }
}

/* Update */

void enigme_update(Enigme *e)
{
    if (e->timer_running) {
        e->time_left = (float)TIMER_DURATION - (float)(SDL_GetTicks() - e->start_ticks) / 1000.0f;

        /* Tick toutes les secondes quand il reste moins de 10s */
        if (e->time_left <= 10.0f && e->snd_tick) {
            Uint32 now = SDL_GetTicks();
            if (now - e->last_tick_ticks >= 1000) {
                Mix_PlayChannel(-1, e->snd_tick, 0);
                e->last_tick_ticks = now;
            }
        }

        if (e->time_left <= 0.0f) {
            e->time_left     = 0.0f;
            e->timer_running = false;
            e->state         = STATE_FAILURE;
            if (e->snd_failure) Mix_PlayChannel(-1, e->snd_failure, 0);
        }
    }

    if (e->state != STATE_PLAYING) {
        e->roto_angle += 0.8f * e->roto_dir;
        if (e->roto_angle >  8.0f) e->roto_dir = -1.0f;
        if (e->roto_angle < -8.0f) e->roto_dir =  1.0f;
        e->roto_scale = 1.0f + 0.07f * sinf((float)SDL_GetTicks() / 600.0f);
    }
}

/* Rendu */

static void render_timer(Enigme *e)
{
    float ratio = e->time_left / (float)TIMER_DURATION;
    if (ratio < 0.0f) ratio = 0.0f;

    SDL_Rect bg   = { TIMER_BAR_X, TIMER_BAR_Y, TIMER_BAR_W, TIMER_BAR_H };
    SDL_Rect fill = { TIMER_BAR_X, TIMER_BAR_Y, (int)(TIMER_BAR_W * ratio), TIMER_BAR_H };

    SDL_SetRenderDrawColor(e->renderer, 40, 20, 10, 255);
    SDL_RenderFillRect(e->renderer, &bg);

    Uint8 r = ratio > 0.5f ? (Uint8)(80 + 175 * (ratio - 0.5f) * 2) : 255;
    Uint8 g = ratio > 0.5f ? 200 : (Uint8)(80 * ratio * 2);
    SDL_SetRenderDrawColor(e->renderer, r, g, 10, 255);
    SDL_RenderFillRect(e->renderer, &fill);

    SDL_SetRenderDrawColor(e->renderer, 180, 100, 20, 255);
    SDL_RenderDrawRect(e->renderer, &bg);
}

static void render_roto(SDL_Renderer *r, SDL_Texture *tex,
                        float angle, float scale, int cx, int cy)
{
    int tw, th;
    SDL_QueryTexture(tex, NULL, NULL, &tw, &th);
    SDL_Rect dst = { cx - (int)(tw*scale)/2, cy - (int)(th*scale)/2,
                     (int)(tw*scale), (int)(th*scale) };
    SDL_RenderCopyEx(r, tex, NULL, &dst, (double)angle, NULL, SDL_FLIP_NONE);
}

void enigme_render(Enigme *e)
{
    SDL_SetRenderDrawColor(e->renderer, 18, 10, 5, 255);
    SDL_RenderClear(e->renderer);

    /* Puzzle courant */
    SDL_Rect pdst = { PUZZLE_X, PUZZLE_Y, PUZZLE_W, PUZZLE_H };
    SDL_RenderCopy(e->renderer, e->tex_puzzle[e->level], NULL, &pdst);

    /* Trou */
    SDL_SetRenderDrawBlendMode(e->renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(e->renderer, 0, 0, 0, 160);
    SDL_RenderFillRect(e->renderer, &e->hole_dst);
    SDL_SetRenderDrawBlendMode(e->renderer, SDL_BLENDMODE_NONE);

    SDL_SetRenderDrawColor(e->renderer, 220, 160, 40, 255);
    SDL_Rect border = { e->hole_dst.x-2, e->hole_dst.y-2,
                        e->hole_dst.w+4, e->hole_dst.h+4 };
    SDL_RenderDrawRect(e->renderer, &border);

    /* Propositions */
    for (int i = 0; i < NB_PROPS; i++) {
        if (!e->props[i].dragging) {
            SDL_SetRenderDrawColor(e->renderer, 180, 100, 30, 255);
            SDL_Rect frame = { e->props[i].dst.x-3, e->props[i].dst.y-3,
                               e->props[i].dst.w+6, e->props[i].dst.h+6 };
            SDL_RenderDrawRect(e->renderer, &frame);
            SDL_RenderCopy(e->renderer, e->props[i].tex, NULL, &e->props[i].dst);
        }
    }

    /* Pièce en drag */
    if (e->dragged >= 0) {
        Piece *p = &e->props[e->dragged];
        SDL_SetRenderDrawBlendMode(e->renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(e->renderer, 0, 0, 0, 80);
        SDL_Rect sh = { p->dst.x+6, p->dst.y+6, p->dst.w, p->dst.h };
        SDL_RenderFillRect(e->renderer, &sh);
        SDL_SetRenderDrawBlendMode(e->renderer, SDL_BLENDMODE_NONE);
        SDL_RenderCopy(e->renderer, p->tex, NULL, &p->dst);
    }

    /* Chrono */
    if (e->state == STATE_PLAYING) render_timer(e);

    /* Message SUCCES / ECHEC */
    SDL_Texture *msg = (e->state == STATE_SUCCESS) ? e->tex_succes :
                       (e->state == STATE_FAILURE)  ? e->tex_echec  : NULL;
    if (msg) {
        SDL_SetRenderDrawBlendMode(e->renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(e->renderer, 0, 0, 0, 140);
        SDL_Rect ov = { 0, 0, WINDOW_W, WINDOW_H };
        SDL_RenderFillRect(e->renderer, &ov);
        SDL_SetRenderDrawBlendMode(e->renderer, SDL_BLENDMODE_NONE);
        render_roto(e->renderer, msg, e->roto_angle, e->roto_scale,
                    WINDOW_W/2, WINDOW_H/2);
    }

    SDL_RenderPresent(e->renderer);
}
