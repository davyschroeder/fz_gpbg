/* Plays the Flipper version of the game from a script, on a PC. test/player.js does the same with the browser
   version, so the two can be compared line by line and picture by picture. See test/run.py for the scripts.

   seed N       a new game (fresh save) with this random seed, on the title screen
   debug        debug mode: every level and guinea pig open, nothing saved
   clear N S    mark level N as cleared with S stars
   pig N        choose a guinea pig (0 Yzma, 1 Chicha, 2 Kronk, 3 Zoef, 4 Pepper)
   play N       go straight into level N (0-71), without its cards
   start N      start level N with its cards
   nocrit       take the critters out of this level
   noslam       the boss does not slam
   cats         put a boulder on every catapult
   tp X Y       put the guinea pig on this cell
   wait         frames until the boss's boulders have landed (at most 300)
   k KEYS       tap keys one after the other (u d l r, o = OK, b = Back), four frames each
   hold KEY N   hold a key for N frames
   f N          N frames without keys
   demo MOVES   walk a solution at once (u d l r, capitals must push a boulder)
   state        print the state of the game
   hash         print a checksum of the picture
   dump NAME    write the picture to $OUT/NAME.pbm
   app          run the app's own main loop (see fzsim.c) */
#include "../gpbg.c"

static Game game;

static uint8_t key_of(char c) {
    return c == 'u' ? KUp : c == 'd' ? KDown : c == 'l' ? KLeft : c == 'r' ? KRight : c == 'o' ? KOk : c == 'b' ? KBack : 0;
}
static void frames(Game* g, int n) {
    for(int i = 0; i < n; i++) game_frame(g);
}
static void state(const Game* g) {
    printf("st=%d lv=%d moves=%d pushes=%d veg=%d px=%d py=%d nb=%d win=%d defeat=%d stars=%d bstage=%d bhp=%d bphase=%d sel=%d tick=%u rng=%u\n",
           (int)g->st, g->lv, g->moves, g->pushes, g->veg_left, g->px, g->py, g->nb, g->win_t, g->defeat_t, stars_now(g), g->bstage,
           g->bhp, g->bphase, g->sel, (unsigned)g->tick, (unsigned)g->rng);
}
int main(void) {
    char line[4096];
    Game* g = &game;
    save_default(&g->save);
    game_init(g, 1);
    while(fgets(line, sizeof(line), stdin)) {
        char cmd[16] = "", arg[4000] = "";
        int n = 0;
        if(sscanf(line, "%15s %3999s %d", cmd, arg, &n) < 1) continue;
        if(!strcmp(cmd, "seed")) {
            memset(g, 0, sizeof(Game));
            save_default(&g->save);
            game_init(g, (uint32_t)strtoul(arg, NULL, 10));
        } else if(!strcmp(cmd, "debug"))
            toggle_debug(g);
        else if(!strcmp(cmd, "clear")) {
            g->save.stars[atoi(arg)] = (uint8_t)n;
            g->save.best[atoi(arg)] = level_defs[atoi(arg)].par;
        } else if(!strcmp(cmd, "pig"))
            g->save.pig = (uint8_t)atoi(arg);
        else if(!strcmp(cmd, "play")) {
            level_load(g, atoi(arg));
            set_state(g, StPlay);
        } else if(!strcmp(cmd, "start"))
            start_level(g, atoi(arg));
        else if(!strcmp(cmd, "nocrit"))
            g->ncrit = 0;
        else if(!strcmp(cmd, "noslam"))
            g->bnext = 1 << 30;
        else if(!strcmp(cmd, "cats")) {
            g->nb = g->boss->ncat;
            for(int i = 0; i < g->nb; i++) {
                g->bx[i] = g->boss->cat[i * 2];
                g->by[i] = g->boss->cat[i * 2 + 1];
            }
        } else if(!strcmp(cmd, "wait")) {
            for(int i = 0; i < 300 && g->bstage != BPlaying; i++) frames(g, 1);
        } else if(!strcmp(cmd, "tp")) {
            g->px = atoi(arg);
            g->py = n;
        }
        else if(!strcmp(cmd, "k")) {
            for(const char* p = arg; *p; p++) {
                g->keys_hit |= key_of(*p);
                g->keys_down |= key_of(*p);
                frames(g, 1);
                g->keys_down = 0;
                frames(g, 3);
            }
        } else if(!strcmp(cmd, "hold")) {
            g->keys_hit |= key_of(arg[0]);
            g->keys_down |= key_of(arg[0]);
            frames(g, n);
            g->keys_down = 0;
        } else if(!strcmp(cmd, "f"))
            frames(g, atoi(arg));
        else if(!strcmp(cmd, "demo")) {
            int bad = 0;
            for(const char* p = arg; *p; p++) {
                char c = *p | 32;
                int pushes = g->pushes;
                bool ok = step(g, c == 'l' ? -1 : c == 'r' ? 1 : 0, c == 'u' ? -1 : c == 'd' ? 1 : 0);
                g->anim = 0;
                if(!ok || (g->pushes > pushes) != (*p < 'a')) bad++;
            }
            printf("demo bad=%d complete=%d moves=%d pushes=%d veg=%d\n", bad, level_complete(g), g->moves, g->pushes, g->veg_left);
        } else if(!strcmp(cmd, "state"))
            state(g);
        else if(!strcmp(cmd, "hash")) {
            uint32_t h = 2166136261u;
            for(size_t i = 0; i < sizeof(g->fb); i++) h = (h ^ g->fb[i]) * 16777619u;
            printf("hash=%08x\n", (unsigned)h);
        } else if(!strcmp(cmd, "dump")) {
            char path[4700];
            const char* out = getenv("OUT");
            snprintf(path, sizeof(path), "%s/%s.pbm", out ? out : ".", arg);
            FILE* f = fopen(path, "wb");
            if(!f) return 3;
            fprintf(f, "P4\n%d %d\n", W, H);
            for(int i = 0; i < W * H / 8; i++) { /* PBM has the leftmost pixel in the highest bit */
                uint8_t b = g->fb[i], r = 0;
                for(int k = 0; k < 8; k++)
                    if(b & (1 << k)) r |= (uint8_t)(0x80 >> k);
                fputc(r, f);
            }
            fclose(f);
        } else if(!strcmp(cmd, "app")) {
            extern int fzsim_sounds, fzsim_draws;
            int32_t r = gpbg_app(NULL);
            printf("app=%d draws=%d sounds=%d\n", (int)r, fzsim_draws, fzsim_sounds);
        } else {
            fprintf(stderr, "unknown command: %s\n", cmd);
            return 2;
        }
    }
    return 0;
}
