 #include "enigme.h"
#include <stdio.h>
#include <stdbool.h>

int main(void)
{
    Enigme e = {0};

    if (!enigme_init(&e)) {
        fprintf(stderr, "Erreur init\n");
        return 1;
    }
    if (!enigme_load_assets(&e)) {
        fprintf(stderr, "Erreur chargement assets\n");
        enigme_free(&e);
        return 1;
    }

    /* Démarrer niveau 0 */
    enigme_start_level(&e, 0);

    bool running = true;
    SDL_Event ev;
    int frame_delay = 1000 / FPS;

    while (running) {
        Uint32 frame_start = SDL_GetTicks();

        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) { running = false; break; }

            if (ev.type == SDL_KEYDOWN) {
                if (ev.key.keysym.sym == SDLK_ESCAPE) { running = false; break; }

                if (ev.key.keysym.sym == SDLK_r) {
                    if (e.state == STATE_FAILURE)
                        enigme_start_level(&e, e.level);   /* rejouer même niveau */
                    else if (e.state == STATE_SUCCESS) {
                        int next = e.level + 1;
                        if (next < NB_LEVELS)
                            enigme_start_level(&e, next);
                        else
                            running = false;            /* dernier niveau réussi → quitter */
                    }
                    continue;
                }
            }

            /* Clic souris après résultat */
            if (ev.type == SDL_MOUSEBUTTONDOWN && e.state != STATE_PLAYING) {
                if (e.state == STATE_SUCCESS) {
                    int next = e.level + 1;
                    if (next < NB_LEVELS)
                        enigme_start_level(&e, next);     /* → niveau suivant */
                    else
                        running = false;                  /* dernier niveau réussi → quitter */
                } else {
                    enigme_start_level(&e, e.level);      /* rejouer */
                }
                continue;
            }

            enigme_handle_event(&e, &ev);
        }

        enigme_update(&e);
        enigme_render(&e);

        Uint32 elapsed = SDL_GetTicks() - frame_start;
        if ((int)elapsed < frame_delay)
            SDL_Delay(frame_delay - elapsed);
    }

    enigme_free(&e);
    return 0;
}
