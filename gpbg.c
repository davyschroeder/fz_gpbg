/*
 * Guinea Pig Boulder Garden - Invict Game Studio
 * Flipper Zero external app (.fap). Build: ufbt launch
 *
 * The Flipper Zero version of the PC game: the same 72 levels in six worlds. Eat all the vegetables first, then
 * the goals appear: push every boulder onto a goal. There is no undo. From world 2 critters patrol the garden,
 * and level 12 of every world is a boss: push the boulders it drops onto the catapults and step on the button.
 *
 * Arrows: walk and push   Back: pause (restart, levels, quit)   OK: choose
 * Back on the title screen, or hold Back: quit
 *
 * The levels, pictures and texts are in gpbg_data.h, made by tools/make_data.py.
 * The browser version in web/ has the same data and the same rules: keep the two the same.
 */
#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>
#include <notification/notification_messages.h>
#include <storage/storage.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "gpbg_data.h"

#define W 128
#define H 64
#define FPS 30
#define BOARD_W 92 /* the board is drawn in the left 92 columns, the panel with the numbers to the right of it */
#define HUD_X 93
#define HUD_W 35
#define HUD_C 110 /* middle of the panel */
#define MAXW 13
#define MAXH 11
#define CELLS (MAXW * MAXH)
#define MAX_B 6
#define MAX_CRIT 3
#define MAX_CAT 3
#define ANIM 3 /* frames a step takes on screen */
#define FIRE_T 22 /* frames the boulders fly from the catapults to the boss */
#define SAVE_MAGIC 0x31425047 /* "GPB1" */
#define SAVE_PATH APP_DATA_PATH("save.bin")
#define MAX_CATCH_UP 3

typedef enum { StStudio, StTitle, StMenu, StLevels, StPigs, StHelp, StCredits, StCard, StPlay, StPause, StWin, StRescue, StEnding } State;
enum { KUp = 1, KDown = 2, KLeft = 4, KRight = 8, KOk = 16, KBack = 32 };
#define KDirs (KUp | KDown | KLeft | KRight)
typedef enum { BNone, BDropping, BPlaying, BFiring, BDown } BossStage;
typedef enum { TrSteadfast, TrHopper, TrPincher, TrChiller, TrTrackless } Trait;
typedef enum { ShRow, ShColumn, ShCross, ShBlock, ShStripes, ShChecker, ShDouble, ShDiagonals, ShScatter, ShRing, ShCount } Shape;
/* sounds, lowest priority first: one frame plays the most important one */
typedef enum {
    SndNone, SndBump, SndMenu, SndPush, SndGrowl, SndEat, SndDrink, SndChill, SndGoal, SndBack, SndOk, SndWarn, SndGoals,
    SndTreasure, SndDrop, SndFire, SndSlam, SndHit, SndDefeat, SndBossDown, SndWin, SndRescue, SndCount
} Snd;
typedef enum { EvTick, EvInput } EvType;
typedef struct {
    EvType type;
    InputEvent input;
} AppEvent;

/* what is kept on the SD card */
typedef struct {
    uint32_t magic;
    uint8_t pig, sound, zoef, pepper;
    uint8_t tips; /* bit per world: its critter has been explained; bit 6: critters in general */
    uint8_t spare[3];
    uint8_t stars[LEVEL_COUNT]; /* 0 = not cleared yet */
    uint16_t best[LEVEL_COUNT]; /* fewest moves */
    uint32_t relics; /* bit per treasure: level / 3 */
} Save;

typedef struct {
    uint8_t n, loop, period, off;
    const uint8_t* xy;
    int8_t index, dir, step, face;
    uint8_t cx, cy, fx, fy;
    int16_t clock, next_to;
} Critter;

typedef struct {
    FuriMutex* mutex;
    uint8_t fb[W * H / 8]; /* the picture: one bit per pixel, 1 = dark */
    uint8_t bg[W * H / 8]; /* the walls of the level, drawn once */
    uint8_t keys_down, keys_hit;
    uint32_t rng;
    uint8_t snd;
    bool quit, debug;
    Save save, kept;
    /* screens */
    State st;
    uint32_t tick; /* frames in this screen */
    int sel, page, card, konami, shake;
    /* the level */
    int lv, lw, lh, T, ox, oy, par;
    bool small, timed, has_relic, got_relic;
    char cells[CELLS]; /* '#' wall, ' ' outside, '.' floor, 'G' goal, 'K' catapult, 'T' button */
    char items[CELLS]; /* c v r w R, or 0 */
    uint8_t bx[MAX_B], by[MAX_B];
    int nb, px, py, face, anim, anim_dx, anim_dy, anim_b;
    int moves, pushes, veg_left, repeat_t, chill, defeat_t, win_t, toast_t, stars_won, goals_t;
    uint32_t clock; /* play time in 1/600 s */
    uint8_t dir_key, queued;
    bool new_best, new_relic;
    char toast[36];
    Critter crit[MAX_CRIT];
    int ncrit, trait, step_len, handover;
    /* the boss fight */
    const BossDef* boss;
    int bstage, bphase, bhp, btimer, bclock, bnext, bwarn, bflash, bhit, bchain, blast, bphase_moves, bphase_pushes;
    bool bchain_now, bhint, bnag;
    uint8_t bset[3];
    uint8_t slam[CELLS];
} Game;

static const uint8_t world_trait[WORLD_COUNT] = {TrSteadfast, TrHopper, TrPincher, TrSteadfast, TrChiller, TrTrackless};
static const char* const help_text[4] = {
    "EAT EVERY VEGETABLE FIRST. A DRINK OF WATER COUNTS TOO. THEN THE GOALS APPEAR: PUSH EVERY BOULDER ONTO A GOAL.",
    "THERE IS NO UNDO. A BOULDER IN A CORNER IS STUCK: BACK = PAUSE, WHERE YOU CAN RESTART. FEW MOVES AND A QUICK RUN GIVE 3 STARS.",
    "CRITTERS WALK THEIR DOTTED ROUTE. TOUCH ONE AND THE LEVEL STARTS AGAIN. A BOULDER ON ITS ROUTE TURNS IT ROUND.",
    "LEVEL 12 IS A BOSS. LOAD EVERY CATAPULT WITH A BOULDER AND STEP ON THE BUTTON. BLINKING TILES GET SLAMMED!",
};
static const char* const credits_text[] = {
    "GUINEA PIG", "BOULDER GARDEN", "FLIPPER ZERO EDITION", "", "", "A GAME BY", "DAVY SCHRO[DER", "", "", "STARRING", "@0", "@1",
    "@2", "@3", "@4", "", "THE WORLDS", "#0", "#1", "#2", "#3", "#4", "#5", "", "", "IN MEMORIAM", "", "KRONK", "ZOEF", "",
    "FOREVER IN OUR GARDEN.", "", "", "", "MADE WITH", "CLAUDE", "", "THE LEVELS COME FROM", "THE PC GAME", "", "",
    "INVICT GAME STUDIO", "DAVYSCHROEDER.NL", "", "", "THANKS FOR PLAYING!",
};
#define CREDIT_LINES ((int)(sizeof(credits_text) / sizeof(credits_text[0])))
static const uint8_t konami[8] = {KUp, KUp, KDown, KDown, KLeft, KRight, KLeft, KRight};

/* ---------- sound ---------- */
static const NotificationSequence seq_bump = {&message_note_c3, &message_delay_10, &message_sound_off, NULL};
static const NotificationSequence seq_menu = {&message_note_a5, &message_delay_10, &message_sound_off, NULL};
static const NotificationSequence seq_push = {&message_note_e3, &message_delay_25, &message_sound_off, NULL};
static const NotificationSequence seq_growl = {
    &message_note_c2, &message_delay_25, &message_note_d2, &message_delay_25, &message_note_c2, &message_delay_25, &message_sound_off, NULL};
static const NotificationSequence seq_eat = {&message_note_e5, &message_delay_25, &message_note_a5, &message_delay_25, &message_sound_off, NULL};
static const NotificationSequence seq_drink = {
    &message_note_g5, &message_delay_25, &message_note_e5, &message_delay_25, &message_note_g5, &message_delay_25, &message_sound_off, NULL};
static const NotificationSequence seq_chill = {&message_note_b6, &message_delay_25, &message_note_fs6, &message_delay_50, &message_sound_off, NULL};
static const NotificationSequence seq_goal = {&message_note_c5, &message_delay_25, &message_note_g5, &message_delay_50, &message_sound_off, NULL};
static const NotificationSequence seq_back = {&message_note_e5, &message_delay_25, &message_note_c5, &message_delay_25, &message_sound_off, NULL};
static const NotificationSequence seq_ok = {&message_note_c5, &message_delay_25, &message_note_e5, &message_delay_25, &message_sound_off, NULL};
static const NotificationSequence seq_warn = {&message_note_a4, &message_delay_25, &message_sound_off, NULL};
static const NotificationSequence seq_goals = {
    &message_note_c5, &message_delay_50, &message_note_e5, &message_delay_50, &message_note_g5, &message_delay_50, &message_note_c6,
    &message_delay_100, &message_sound_off, NULL};
static const NotificationSequence seq_treasure = {
    &message_note_e6, &message_delay_50, &message_note_g6, &message_delay_50, &message_note_b6, &message_delay_50, &message_note_e7,
    &message_delay_100, &message_sound_off, NULL};
static const NotificationSequence seq_drop = {&message_vibro_on, &message_note_g2, &message_delay_50, &message_sound_off, &message_vibro_off, NULL};
static const NotificationSequence seq_fire = {
    &message_note_c4, &message_delay_25, &message_note_g4, &message_delay_25, &message_note_c5, &message_delay_25, &message_note_g5,
    &message_delay_25, &message_note_c6, &message_delay_50, &message_sound_off, NULL};
static const NotificationSequence seq_slam = {
    &message_vibro_on, &message_note_c2, &message_delay_50, &message_note_a1, &message_delay_50, &message_sound_off, &message_vibro_off, NULL};
static const NotificationSequence seq_hit = {
    &message_note_g5, &message_delay_25, &message_note_c5, &message_delay_25, &message_note_g4, &message_delay_50, &message_sound_off, NULL};
static const NotificationSequence seq_defeat = {
    &message_vibro_on, &message_note_e4, &message_delay_100, &message_note_c4, &message_delay_100, &message_note_g3, &message_delay_100,
    &message_sound_off, &message_vibro_off, NULL};
static const NotificationSequence seq_bossdown = {
    &message_vibro_on, &message_note_g4, &message_delay_50, &message_note_e4, &message_delay_50, &message_note_c4, &message_delay_50,
    &message_note_g3, &message_delay_50, &message_note_c3, &message_delay_250, &message_sound_off, &message_vibro_off, NULL};
/* the wheek, then the win tune */
static const NotificationSequence seq_win = {
    &message_note_c6, &message_delay_25, &message_note_g6, &message_delay_25, &message_note_c7, &message_delay_50, &message_sound_off,
    &message_delay_25, &message_note_c6, &message_delay_25, &message_note_g6, &message_delay_25, &message_note_c7, &message_delay_50,
    &message_sound_off, &message_delay_50, &message_note_c5, &message_delay_50, &message_note_e5, &message_delay_50, &message_note_g5,
    &message_delay_50, &message_note_c6, &message_delay_250, &message_sound_off, NULL};
static const NotificationSequence seq_rescue = {
    &message_note_g5, &message_delay_50, &message_note_c6, &message_delay_50, &message_note_e6, &message_delay_50, &message_note_g6,
    &message_delay_100, &message_note_e6, &message_delay_50, &message_note_g6, &message_delay_250, &message_sound_off, NULL};
static const NotificationSequence* const sounds[SndCount] = {
    NULL, &seq_bump, &seq_menu, &seq_push, &seq_growl, &seq_eat, &seq_drink, &seq_chill, &seq_goal, &seq_back, &seq_ok, &seq_warn,
    &seq_goals, &seq_treasure, &seq_drop, &seq_fire, &seq_slam, &seq_hit, &seq_defeat, &seq_bossdown, &seq_win, &seq_rescue,
};

static void sound(Game* g, Snd s) {
    if(s > g->snd) g->snd = s;
}

/* ---------- random numbers: the same ones as the browser version ---------- */
static uint32_t rnd(Game* g) {
    g->rng = g->rng * 1664525u + 1013904223u;
    return g->rng >> 8;
}
static int rnd_n(Game* g, int n) {
    return n > 0 ? (int)(rnd(g) % (uint32_t)n) : 0;
}

/* ---------- drawing: c is 1 dark, 0 lit, 2 the other way round ---------- */
static void px(Game* g, int x, int y, int c) {
    if(x < 0 || y < 0 || x >= W || y >= H) return;
    uint8_t m = (uint8_t)(1u << (x & 7)), *p = &g->fb[y * (W / 8) + (x >> 3)];
    if(c == 1)
        *p |= m;
    else if(c == 0)
        *p &= (uint8_t)~m;
    else
        *p ^= m;
}
static void box(Game* g, int x, int y, int w, int h, int c) {
    for(int j = 0; j < h; j++)
        for(int i = 0; i < w; i++) px(g, x + i, y + j, c);
}
static void frame(Game* g, int x, int y, int w, int h, int c) {
    box(g, x, y, w, 1, c);
    box(g, x, y + h - 1, w, 1, c);
    box(g, x, y + 1, 1, h - 2, c);
    box(g, x + w - 1, y + 1, 1, h - 2, c);
}
static void spr(Game* g, int id, int x, int y, bool flip) {
    const Spr* s = &sprs[id];
    const char* p = spr_px + s->ofs;
    for(int j = 0; j < s->h; j++)
        for(int i = 0; i < s->w; i++) {
            char ch = p[j * s->w + (flip ? s->w - 1 - i : i)];
            if(ch == 'X')
                px(g, x + i, y + j, 1);
            else if(ch == 'o')
                px(g, x + i, y + j, 0);
        }
}
/* a picture in one colour: only its dark pixels, drawn dark (1), lit (0) or the other way round (2) */
static void spr_c(Game* g, int id, int x, int y, int c) {
    const Spr* s = &sprs[id];
    for(int j = 0; j < s->h; j++)
        for(int i = 0; i < s->w; i++)
            if(spr_px[s->ofs + j * s->w + i] == 'X') px(g, x + i, y + j, c);
}
/* text in the 3x5 font, s times enlarged; '[' is the E with two dots */
static void txt(Game* g, const char* t, int x, int y, int s, int c) {
    for(; *t; t++, x += 4 * s) {
        if(*t < 32 || *t > 91) continue;
        uint16_t gl = font[*t - 32];
        for(int k = 0; k < 15; k++)
            if(gl & (1 << k)) box(g, x + (k % 3) * s, y + (k / 3) * s, s, s, c);
    }
}
static int tw(const char* t, int s) {
    int n = (int)strlen(t);
    return n ? n * 4 * s - s : 0;
}
static void ctxt(Game* g, const char* t, int cx, int y, int s, int c) {
    txt(g, t, cx - tw(t, s) / 2, y, s, c);
}
/* text in lines of at most n characters, centred on x or starting at x; gives the y under the last line */
static int wrap(Game* g, const char* t, int x, int y, int n, int c, bool centre) {
    char line[36];
    if(n > 34) n = 34;
    while(*t) {
        int len = (int)strlen(t), cut = len;
        if(len > n) {
            cut = n;
            while(cut > 0 && t[cut] != ' ') cut--;
            if(cut == 0) cut = n;
        }
        memcpy(line, t, (size_t)cut);
        line[cut] = 0;
        if(centre)
            ctxt(g, line, x, y, 1, c);
        else
            txt(g, line, x, y, 1, c);
        y += 7;
        t += cut;
        while(*t == ' ') t++;
    }
    return y;
}
/* a dark bar with lit text in it */
static void bar(Game* g, const char* t, int y) {
    box(g, 0, y, W, 9, 1);
    ctxt(g, t, W / 2, y + 2, 1, 0);
}

/* ---------- saving ---------- */
static void save_default(Save* s) {
    memset(s, 0, sizeof(Save));
    s->magic = SAVE_MAGIC;
    s->sound = 1;
}
static void save_load(Game* g) {
    save_default(&g->save);
    Storage* s = furi_record_open(RECORD_STORAGE);
    File* f = storage_file_alloc(s);
    if(storage_file_open(f, SAVE_PATH, FSAM_READ, FSOM_OPEN_EXISTING)) {
        Save in;
        if(storage_file_read(f, &in, sizeof(in)) == sizeof(in) && in.magic == SAVE_MAGIC && in.pig < PIG_COUNT) g->save = in;
    }
    storage_file_close(f);
    storage_file_free(f);
    furi_record_close(RECORD_STORAGE);
}
/* in debug mode nothing is written: it plays on a copy */
static void save_write(Game* g) {
    if(g->debug) return;
    Storage* s = furi_record_open(RECORD_STORAGE);
    File* f = storage_file_alloc(s);
    if(storage_file_open(f, SAVE_PATH, FSAM_WRITE, FSOM_CREATE_ALWAYS)) storage_file_write(f, &g->save, sizeof(Save));
    storage_file_close(f);
    storage_file_free(f);
    furi_record_close(RECORD_STORAGE);
}
static bool playable(const Game* g, int lv) {
    return lv <= 0 || g->debug || g->save.stars[lv - 1] > 0;
}
/* the next level to play: the first open one that is not cleared yet */
static int frontier(const Game* g) {
    int last = 0;
    for(int i = 0; i < LEVEL_COUNT; i++) {
        if(!playable(g, i)) break;
        last = i;
        if(g->save.stars[i] == 0) return i;
    }
    return last;
}
static bool pig_free(const Game* g, int pig) {
    return pig < 3 || g->debug || (pig == 3 ? g->save.zoef : g->save.pepper);
}
static int count_stars(const Game* g) {
    int n = 0;
    for(int i = 0; i < LEVEL_COUNT; i++) n += g->save.stars[i];
    return n;
}
static int count_relics(const Game* g) {
    int n = 0;
    for(int i = 0; i < LEVEL_COUNT / 3; i++)
        if(g->save.relics & (1u << i)) n++;
    return n;
}

/* ---------- the level ---------- */
static bool is_wall(const Game* g, int x, int y) {
    if(x < 0 || y < 0 || x >= g->lw || y >= g->lh) return true;
    char c = g->cells[y * MAXW + x];
    return c == '#' || c == ' ';
}
static int boulder_at(const Game* g, int x, int y) {
    for(int i = 0; i < g->nb; i++)
        if(g->bx[i] == x && g->by[i] == y) return i;
    return -1;
}
/* where a cell is on the screen: the outer ring of the map is drawn one pixel thick */
static int cell_x(const Game* g, int x) {
    return x <= 0 ? g->ox : g->ox + 1 + (x - 1) * g->T;
}
static int cell_y(const Game* g, int y) {
    return y <= 0 ? g->oy : g->oy + 1 + (y - 1) * g->T;
}
/* the wall pattern of every world: which pixels of a wall stay lit */
static bool wall_lit(int world, int x, int y) {
    switch(world) {
    case 0: /* hedge */
        return ((x + 2 * y) & 3) == 0;
    case 1: /* temple blocks */
        return (y & 3) == 3 || ((x + ((y >> 2) & 1) * 4) & 7) == 7;
    case 2: /* bamboo */
        return x % 3 == 2;
    case 3: /* sandstone */
        return y % 3 == 2 || ((x + ((y / 3) & 1) * 2) & 3) == 3;
    case 4: /* ice */
        return ((x + y) & 3) == 0 || ((x - y) & 3) == 0;
    default: /* palace studs */
        return (x & 3) == 1 && (y & 3) == 1;
    }
}
static void draw_walls(Game* g) {
    int world = g->lv / PER_WORLD;
    memset(g->fb, 0, sizeof(g->fb));
    for(int y = 0; y < g->lh; y++)
        for(int x = 0; x < g->lw; x++) {
            if(g->cells[y * MAXW + x] != '#') continue;
            bool ex = x == 0 || x == g->lw - 1, ey = y == 0 || y == g->lh - 1;
            int x0 = cell_x(g, x), y0 = cell_y(g, y), w = ex ? 1 : g->T, h = ey ? 1 : g->T;
            for(int j = 0; j < h; j++)
                for(int i = 0; i < w; i++) px(g, x0 + i, y0 + j, (ex || ey || !wall_lit(world, x0 + i, y0 + j)) ? 1 : 0);
        }
    memcpy(g->bg, g->fb, sizeof(g->fb));
}
static void say(Game* g, const char* t) {
    snprintf(g->toast, sizeof(g->toast), "%s", t);
    g->toast_t = 75;
}
static int cat_loaded(const Game* g) {
    int n = 0;
    for(int i = 0; i < g->boss->ncat; i++)
        if(boulder_at(g, g->boss->cat[i * 2], g->boss->cat[i * 2 + 1]) >= 0) n++;
    return n;
}

/* --- critters --- */
static bool crit_free(const Game* g, int x, int y, int self) {
    if(is_wall(g, x, y) || boulder_at(g, x, y) >= 0) return false;
    for(int i = 0; i < g->ncrit; i++) {
        const Critter* o = &g->crit[i];
        if(i != self && ((o->cx == x && o->cy == y) || (o->step >= 0 && o->fx == x && o->fy == y))) return false;
    }
    return true;
}
/* a boulder can't be pushed onto a critter, or onto the cell it is just leaving */
static bool crit_taken(const Game* g, int x, int y) {
    for(int i = 0; i < g->ncrit; i++) {
        const Critter* c = &g->crit[i];
        if((c->cx == x && c->cy == y) || (c->step >= 0 && c->fx == x && c->fy == y)) return true;
    }
    return false;
}
/* the cell a critter is seen in: its old one until almost halfway through its step */
static void crit_visible(const Game* g, const Critter* c, int* x, int* y) {
    bool old = c->step >= 0 && c->step < g->handover;
    *x = old ? c->fx : c->cx;
    *y = old ? c->fy : c->cy;
}
static bool crit_touches(const Game* g) {
    for(int i = 0; i < g->ncrit; i++) {
        int x, y;
        crit_visible(g, &g->crit[i], &x, &y);
        if(x == g->px && y == g->py) return true;
    }
    return false;
}
static bool crit_chills(const Game* g) {
    if(g->trait != TrChiller) return false;
    for(int i = 0; i < g->ncrit; i++) {
        int x, y;
        crit_visible(g, &g->crit[i], &x, &y);
        if(abs(x - g->px) + abs(y - g->py) == 1) return true;
    }
    return false;
}
static int crit_next(const Critter* c, int dir) {
    if(c->loop) return ((c->index + dir) % c->n + c->n) % c->n;
    int i = c->index + dir;
    return i < 0 || i >= c->n ? -1 : i;
}
static void crit_go(Critter* c, int x, int y) {
    c->fx = c->cx;
    c->fy = c->cy;
    c->cx = (uint8_t)x;
    c->cy = (uint8_t)y;
    c->step = 0;
    if(c->cx != c->fx) c->face = c->cx > c->fx ? 1 : -1;
}
static void crit_tick(Game* g) {
    int lunge_after = g->trait == TrPincher ? 6 : 10, chance = g->trait == TrPincher ? 75 : g->trait == TrSteadfast ? 0 : 40;
    for(int i = 0; i < g->ncrit; i++) {
        Critter* c = &g->crit[i];
        if(c->step >= 0 && ++c->step >= g->step_len) c->step = -1;
        c->clock--;
        bool next = abs(c->cx - g->px) + abs(c->cy - g->py) == 1;
        c->next_to = (int16_t)(next && c->step < 0 ? c->next_to + 1 : 0);
        if(c->clock > 0 || c->step >= 0) continue;
        if(c->off) { /* back onto its route after a lunge */
            c->clock = (int16_t)(c->clock + c->period / 2);
            if(crit_free(g, c->xy[c->index * 2], c->xy[c->index * 2 + 1], i)) {
                crit_go(c, c->xy[c->index * 2], c->xy[c->index * 2 + 1]);
                c->off = 0;
            }
        } else if(chance > 0 && c->next_to >= lunge_after && rnd_n(g, 100) < chance && crit_free(g, g->px, g->py, i)) {
            /* the lunge: one quick step onto the guinea pig's cell */
            c->clock = (int16_t)(c->clock + c->period * 6 / 10);
            crit_go(c, g->px, g->py);
            c->off = 1;
            c->next_to = 0;
        } else {
            c->clock = (int16_t)(c->clock + c->period);
            int ni = crit_next(c, c->dir);
            if(ni < 0 || !crit_free(g, c->xy[ni * 2], c->xy[ni * 2 + 1], i)) {
                /* the end of its lane, or a boulder or another critter in the way: turn round */
                c->dir = (int8_t)-c->dir;
                ni = crit_next(c, c->dir);
                if(ni >= 0 && !crit_free(g, c->xy[ni * 2], c->xy[ni * 2 + 1], i)) ni = -1;
            }
            if(ni >= 0) {
                c->index = (int8_t)ni;
                crit_go(c, c->xy[ni * 2], c->xy[ni * 2 + 1]);
            }
        }
    }
}

/* --- the boss --- */
static void boss_start_phase(Game* g, bool restart) {
    memset(g->slam, 0, sizeof(g->slam));
    g->bwarn = g->bflash = g->bchain = 0;
    g->bchain_now = false;
    if(!restart) {
        g->bphase_moves = g->moves;
        g->bphase_pushes = g->pushes;
    }
    g->moves = g->bphase_moves;
    g->pushes = g->bphase_pushes;
    g->nb = 0;
    g->px = g->boss->trig[0];
    g->py = g->boss->trig[1];
    g->anim = 0;
    g->queued = 0;
    g->bhint = g->bnag = false;
    g->bstage = BDropping;
    g->btimer = 0;
}
/* a new fight: full health, round 1, and new places for the boulders */
static void boss_reset(Game* g) {
    g->bphase = 0;
    g->bhp = 3;
    g->bhit = 0;
    g->moves = g->pushes = 0;
    g->par = 0;
    for(int i = 0; i < 3; i++) {
        g->bset[i] = (uint8_t)rnd_n(g, DROP_SETS);
        g->par += g->boss->moves[i][g->bset[i]];
    }
    boss_start_phase(g, false);
}
static const uint8_t* boss_drop_set(const Game* g) {
    return boss_drops + g->boss->drops[g->bphase] + g->bset[g->bphase] * g->boss->ncat * 2;
}
/* frames between two strikes (which 0) or of the warning before one (which 1): later worlds and a hurt boss are faster */
static int boss_pace(const Game* g, int which) {
    static const uint16_t f1000[WORLD_COUNT] = {425, 489, 562, 646, 646, 855};
    int den = f1000[g->lv / PER_WORLD] * (2 + (3 - g->bhp)), num = which ? 108000 : 44400;
    return (num + den / 2) / den;
}
static void slam_add(Game* g, int x, int y) {
    if(!is_wall(g, x, y)) g->slam[y * MAXW + x] = 1;
}
static void slam_line(Game* g, bool row, int index) {
    if(index < 0 || index >= (row ? g->lh : g->lw)) return;
    int n = row ? g->lw : g->lh;
    for(int i = 0; i < n; i++) slam_add(g, row ? i : index, row ? index : i);
}
static void slam_shape(Game* g, int shape) {
    int w = g->lv / PER_WORLD, x = g->px, y = g->py;
    switch(shape) {
    case ShRow:
        slam_line(g, true, y);
        break;
    case ShColumn:
        slam_line(g, false, x);
        break;
    case ShCross:
        slam_line(g, true, y);
        slam_line(g, false, x);
        break;
    case ShBlock: { /* a block around the guinea pig, five wide from world 4 */
        int hw = w >= 3 ? 2 : 1;
        for(int dy = -1; dy <= 1; dy++)
            for(int dx = -hw; dx <= hw; dx++) slam_add(g, x + dx, y + dy);
        break;
    }
    case ShStripes: { /* every other row or column, the guinea pig's included */
        bool rows = w == 0 || rnd_n(g, 100) < 50;
        int n = rows ? g->lh : g->lw, mine = rows ? y : x;
        for(int i = 0; i < n; i++)
            if(((i - mine) & 1) == 0) slam_line(g, rows, i);
        break;
    }
    case ShChecker:
        for(int j = 0; j < g->lh; j++)
            for(int i = 0; i < g->lw; i++)
                if(((i + j - x - y) & 1) == 0) slam_add(g, i, j);
        break;
    case ShDouble: { /* the guinea pig's line and the one two away: the gap between them is safe */
        bool rows = rnd_n(g, 100) < 50;
        int mine = rows ? y : x, other = mine + (rnd_n(g, 100) < 50 ? 2 : -2);
        slam_line(g, rows, mine);
        slam_line(g, rows, other);
        break;
    }
    case ShDiagonals:
        for(int k = -MAXW; k <= MAXW; k++) {
            slam_add(g, x + k, y + k);
            slam_add(g, x + k, y - k);
        }
        break;
    case ShScatter:
        for(int j = 0; j < g->lh; j++)
            for(int i = 0; i < g->lw; i++)
                if(rnd_n(g, 100) < 35) slam_add(g, i, j);
        slam_add(g, x, y);
        break;
    default: /* the ring: everything around the guinea pig, its own cell stays safe */
        for(int dy = -2; dy <= 2; dy++)
            for(int dx = -2; dx <= 2; dx++)
                if(dx || dy) slam_add(g, x + dx, y + dy);
        say(g, "STAND STILL!");
        break;
    }
}
/* a safe cell must be within two steps: otherwise a cell next to the guinea pig is spared */
static void slam_escape(Game* g) {
    static const int8_t dx[4] = {0, 0, -1, 1}, dy[4] = {-1, 1, 0, 0};
    if(!g->slam[g->py * MAXW + g->px]) return;
    uint8_t seen[CELLS], ring[4] = {0}, front[16] = {0}, next[16] = {0};
    int nring = 0, nfront = 1, nnext;
    memset(seen, 0, sizeof(seen));
    front[0] = (uint8_t)(g->py * MAXW + g->px);
    seen[front[0]] = 1;
    for(int depth = 0; depth < 2; depth++) {
        nnext = 0;
        for(int f = 0; f < nfront; f++)
            for(int d = 0; d < 4; d++) {
                int x = front[f] % MAXW + dx[d], y = front[f] / MAXW + dy[d];
                if(is_wall(g, x, y) || seen[y * MAXW + x] || boulder_at(g, x, y) >= 0) continue;
                seen[y * MAXW + x] = 1;
                if(!g->slam[y * MAXW + x]) return;
                if(nnext < 16) next[nnext++] = (uint8_t)(y * MAXW + x);
                if(depth == 0) ring[nring++] = (uint8_t)(y * MAXW + x);
            }
        memcpy(front, next, sizeof(front));
        nfront = nnext;
    }
    if(nring > 0)
        g->slam[ring[rnd_n(g, nring)]] = 0;
    else
        g->slam[g->py * MAXW + g->px] = 0; /* boxed in completely */
}
static void slam_pick(Game* g) {
    int w = g->lv / PER_WORLD, lost = 3 - g->bhp;
    bool chained = g->bchain_now;
    g->bchain_now = false;
    memset(g->slam, 0, sizeof(g->slam));
    if(lost == 0) { /* full health: a line, often the one the guinea pig is on */
        bool row = w == 0 || rnd_n(g, 100) < 50;
        int index = rnd_n(g, 100) < 55 ? (row ? g->py : g->px) : 1 + rnd_n(g, (row ? g->lh : g->lw) - 2);
        slam_line(g, row, index);
        if(w >= 3 && rnd_n(g, 100) < 30) slam_line(g, row, index + (rnd_n(g, 100) < 50 ? 2 : -2));
        return;
    }
    uint8_t pool[ShCount];
    int n = 0;
    for(int s = 0; s < ShCount; s++) {
        if(s == g->blast) continue;
        if(s <= ShStripes || (s <= ShDouble && w >= 1) || (s <= ShScatter && s > ShDouble && w >= 2) || (s == ShRing && w >= 3))
            pool[n++] = (uint8_t)s;
    }
    int shape = pool[rnd_n(g, n)];
    g->blast = shape;
    slam_shape(g, shape);
    bool last = g->bhp <= 1;
    int combo = w < 2 ? 0 : last ? 20 + 10 * (w - 2) : (w >= 4 ? 15 : 0);
    if(shape != ShRing && rnd_n(g, 100) < combo) { /* later worlds: two patterns at once */
        int m = 0;
        for(int i = 0; i < n; i++)
            if(pool[i] != shape && pool[i] != ShRing && pool[i] != ShChecker && pool[i] != ShScatter) pool[m++] = pool[i];
        if(m > 0) slam_shape(g, pool[rnd_n(g, m)]);
    }
    slam_escape(g);
    if(w >= 4 && !chained && g->bchain == 0 && rnd_n(g, 100) < (last ? 25 + 15 * (w - 4) : 15)) g->bchain = 1;
}
static void defeat(Game* g) {
    if(g->defeat_t > 0 || g->win_t > 0) return;
    g->defeat_t = FPS;
    g->queued = 0;
    sound(g, SndDefeat);
}
static void boss_slam(Game* g) {
    if(g->bwarn > 0) {
        if(--g->bwarn == 0) { /* the strike */
            bool hit = g->slam[g->py * MAXW + g->px] != 0;
            g->bflash = 4;
            g->shake = 8;
            sound(g, SndSlam);
            g->bnext = g->bclock + boss_pace(g, 0) * (80 + rnd_n(g, 41)) / 100;
            if(g->bchain > 0) {
                g->bchain--;
                g->bchain_now = true;
                g->bnext = g->bclock + 4;
            }
            if(hit) defeat(g);
        } else if(g->bwarn % 15 == 0)
            sound(g, SndWarn);
        return;
    }
    if(g->bclock < g->bnext) return;
    slam_pick(g);
    g->slam[g->boss->trig[1] * MAXW + g->boss->trig[0]] = 0; /* the button is always safe */
    bool any = false;
    for(int i = 0; i < CELLS; i++)
        if(g->slam[i]) any = true;
    if(!any) {
        g->bnext = g->bclock + FPS;
        return;
    }
    g->bwarn = boss_pace(g, 1);
    sound(g, SndWarn);
}
static void win(Game* g);
static void boss_tick(Game* g) {
    g->btimer++;
    if(g->bhit > 0) g->bhit--;
    if(g->bflash > 0 && --g->bflash == 0) memset(g->slam, 0, sizeof(g->slam));
    switch(g->bstage) {
    case BDropping:
        if(g->btimer == 21) { /* the boulders land */
            const uint8_t* d = boss_drop_set(g);
            g->nb = g->boss->ncat;
            for(int i = 0; i < g->nb; i++) {
                g->bx[i] = d[i * 2];
                g->by[i] = d[i * 2 + 1];
            }
            g->shake = 5;
            sound(g, SndDrop);
        }
        if(g->btimer >= 27) {
            g->bstage = BPlaying;
            g->bnext = g->bclock + boss_pace(g, 0) * (75 + rnd_n(g, 26)) / 100;
        }
        break;
    case BPlaying:
        g->bclock++;
        boss_slam(g);
        if(!g->bhint && cat_loaded(g) == g->boss->ncat) {
            g->bhint = true;
            say(g, "ALL LOADED: STEP ON THE BUTTON!");
        }
        break;
    case BFiring:
        if(g->btimer == FIRE_T) { /* the volley hits */
            g->bhp--;
            g->bhit = 12;
            g->shake = 6;
            if(g->bhp <= 0) {
                g->bstage = BDown;
                g->btimer = 0;
                sound(g, SndBossDown);
                break;
            }
            sound(g, SndHit);
            g->bphase++;
            g->bphase_moves = g->moves;
            g->bphase_pushes = g->pushes;
            say(g, g->bhp == 1 ? "LAST LIFE: THE BOSS IS FURIOUS!" : "HIT! THE BOSS GETS ANGRY!");
        }
        if(g->btimer >= FIRE_T + 39) boss_start_phase(g, false);
        break;
    case BDown:
        if(g->btimer >= 78) {
            g->bstage = BNone;
            win(g);
        }
        break;
    default:
        break;
    }
}
/* after every step in a boss level: on the button with every catapult loaded, they fire */
static void boss_moved(Game* g) {
    if(g->bstage != BPlaying) return;
    if(g->px != g->boss->trig[0] || g->py != g->boss->trig[1]) {
        g->bnag = false;
        return;
    }
    int loaded = cat_loaded(g);
    if(loaded == g->boss->ncat) {
        g->bstage = BFiring;
        g->btimer = 0;
        g->bwarn = g->bflash = 0;
        memset(g->slam, 0, sizeof(g->slam));
        for(int i = 0; i < g->boss->ncat; i++) {
            int b = boulder_at(g, g->boss->cat[i * 2], g->boss->cat[i * 2 + 1]);
            if(b >= 0) {
                g->nb--;
                g->bx[b] = g->bx[g->nb];
                g->by[b] = g->by[g->nb];
            }
        }
        sound(g, SndFire);
    } else if(!g->bnag) {
        g->bnag = true;
        snprintf(g->toast, sizeof(g->toast), "LOAD EVERY CATAPULT FIRST! %d/%d", loaded, g->boss->ncat);
        g->toast_t = 75;
    }
}

/* --- loading a level --- */
static void level_load(Game* g, int lv) {
    const LevelDef* d = &level_defs[lv];
    int world = lv / PER_WORLD;
    g->lv = lv;
    g->lw = d->w;
    g->lh = d->h;
    g->T = 62 / (d->h - 2);
    if((BOARD_W - 2) / (d->w - 2) < g->T) g->T = (BOARD_W - 2) / (d->w - 2);
    if(g->T > 8) g->T = 8;
    g->small = g->T < 8;
    g->ox = (BOARD_W - ((d->w - 2) * g->T + 2)) / 2;
    g->oy = (H - ((d->h - 2) * g->T + 2)) / 2;
    g->nb = g->veg_left = 0;
    g->has_relic = g->got_relic = false;
    memset(g->cells, ' ', sizeof(g->cells));
    memset(g->items, 0, sizeof(g->items));
    for(int y = 0; y < d->h; y++)
        for(int x = 0; x < d->w; x++) {
            char ch = level_maps[d->map + y * d->w + x];
            int i = y * MAXW + x;
            g->cells[i] = (ch == '#' || ch == ' ' || ch == 'G' || ch == 'K' || ch == 'T') ? ch : '.';
            if(ch == 'c' || ch == 'v' || ch == 'r' || ch == 'w') {
                g->items[i] = ch;
                g->veg_left++;
            } else if(ch == 'R') {
                g->items[i] = ch;
                g->has_relic = true;
            } else if(ch == 'P') {
                g->px = x;
                g->py = y;
            } else if(ch == 'B' && g->nb < MAX_B) {
                g->bx[g->nb] = (uint8_t)x;
                g->by[g->nb] = (uint8_t)y;
                g->nb++;
            }
        }
    g->face = 1;
    g->anim = g->moves = g->pushes = g->chill = g->defeat_t = g->win_t = g->toast_t = g->shake = g->goals_t = 0;
    g->anim_b = -1;
    g->clock = 0;
    g->dir_key = g->queued = 0;
    g->par = d->par;
    g->timed = d->boss == 255 && !(lv == 0 && g->save.stars[0] == 0);
    /* the critters */
    g->trait = world_trait[world];
    g->step_len = g->trait == TrHopper ? 9 : 16;
    g->handover = g->trait == TrHopper ? 4 : 7;
    g->ncrit = d->npat;
    for(int i = 0; i < g->ncrit; i++) {
        const PatrolDef* p = &patrol_defs[d->pat + i];
        Critter* c = &g->crit[i];
        c->n = p->n;
        c->loop = p->loop;
        c->period = p->period;
        c->xy = p->xy;
        c->index = 0;
        c->dir = 1;
        c->step = -1;
        c->off = 0;
        c->next_to = 0;
        c->cx = c->fx = p->xy[0];
        c->cy = c->fy = p->xy[1];
        c->face = p->xy[2] < p->xy[0] ? -1 : 1;
        c->clock = (int16_t)(p->period * (35 + 30 * i) / 100); /* out of step with each other */
    }
    /* the boss */
    g->boss = d->boss == 255 ? NULL : &boss_defs[d->boss];
    g->bstage = BNone;
    g->bclock = g->bnext = g->bwarn = g->bflash = g->bhit = 0;
    g->blast = ShRow;
    memset(g->slam, 0, sizeof(g->slam));
    draw_walls(g);
    if(g->boss) boss_reset(g);
}
/* round half to even, as the PC game rounds */
static int rhe(int num, int den) {
    int q = num / den, r = num % den;
    if(r * 2 > den || (r * 2 == den && (q & 1))) q++;
    return q;
}
/* the stars a run is worth right now: by moves and, in a timed level, by time (the lower of the two) */
static int stars_now(const Game* g) {
    int extra = g->save.pig == 3 ? 2 : 0; /* Zoef */
    int three = g->par + 4 + rhe(g->par, 10) + extra, two = g->par + 12 + rhe(g->par, 4) + extra;
    int s = g->moves <= three ? 3 : g->moves <= two ? 2 : 1;
    if(g->timed) {
        uint32_t t3 = level_defs[g->lv].par_time, t2 = (t3 * 3 + 20 + 4) / 5 * 5;
        int by_time = g->clock <= t3 * 600 ? 3 : g->clock <= t2 * 600 ? 2 : 1;
        if(by_time < s) s = by_time;
    }
    return s;
}
static bool level_complete(const Game* g) {
    if(g->boss || g->veg_left > 0) return false;
    int goals = 0;
    for(int y = 0; y < g->lh; y++)
        for(int x = 0; x < g->lw; x++)
            if(g->cells[y * MAXW + x] == 'G') {
                goals++;
                if(boulder_at(g, x, y) < 0) return false;
            }
    return goals > 0;
}
static void win(Game* g) {
    g->win_t = 24;
    g->queued = 0;
    g->stars_won = stars_now(g);
    sound(g, SndWin);
}
/* the result goes into the save: stars, fewest moves, the treasure, a freed friend */
static void win_store(Game* g) {
    Save* s = &g->save;
    int lv = g->lv;
    g->new_best = s->stars[lv] > 0 && g->moves < s->best[lv];
    if(s->stars[lv] == 0 || g->moves < s->best[lv]) s->best[lv] = (uint16_t)g->moves;
    if(g->stars_won > s->stars[lv]) s->stars[lv] = (uint8_t)g->stars_won;
    g->new_relic = g->got_relic && !(s->relics & (1u << (lv / 3)));
    if(g->got_relic) s->relics |= 1u << (lv / 3);
    g->card = 0;
    if(g->boss && g->boss->captive == 1 && !s->zoef) {
        s->zoef = 1;
        g->card = 3; /* the rescue screen shows this guinea pig */
    }
    if(g->boss && g->boss->captive == 2 && !s->pepper) {
        s->pepper = 1;
        g->card = 4;
    }
    save_write(g);
}
static bool step(Game* g, int dx, int dy) {
    int tx = g->px + dx, ty = g->py + dy;
    if(dx) g->face = dx;
    if(is_wall(g, tx, ty)) return false;
    int b = boulder_at(g, tx, ty);
    if(b >= 0) {
        int nx = tx + dx, ny = ty + dy;
        if(is_wall(g, nx, ny) || g->cells[ny * MAXW + nx] == 'T' || boulder_at(g, nx, ny) >= 0 || crit_taken(g, nx, ny)) {
            sound(g, SndBump);
            return false;
        }
        g->bx[b] = (uint8_t)nx;
        g->by[b] = (uint8_t)ny;
        g->pushes++;
        sound(g, g->save.pig == 2 ? SndGrowl : SndPush);
        if(g->cells[ny * MAXW + nx] == 'G' && g->veg_left == 0) sound(g, SndGoal);
    }
    g->px = tx;
    g->py = ty;
    g->moves++;
    g->anim = ANIM;
    g->anim_dx = dx;
    g->anim_dy = dy;
    g->anim_b = b;
    char it = g->items[ty * MAXW + tx];
    if(it) {
        g->items[ty * MAXW + tx] = 0;
        if(it == 'R') {
            g->got_relic = true;
            sound(g, SndTreasure);
            snprintf(g->toast, sizeof(g->toast), "%s!", treasure_names[g->lv / PER_WORLD]);
            g->toast_t = 45;
        } else {
            sound(g, it == 'w' ? SndDrink : SndEat);
            if(--g->veg_left == 0) { /* the goals blink in */
                sound(g, SndGoals);
                g->goals_t = 36;
            }
        }
    }
    if(g->boss)
        boss_moved(g);
    else if(level_complete(g))
        win(g);
    if(crit_touches(g))
        defeat(g);
    else if(crit_chills(g)) {
        g->chill = FPS / 2;
        sound(g, SndChill);
    }
    return true;
}
static void go(Game* g, uint8_t key) {
    step(g, key == KLeft ? -1 : key == KRight ? 1 : 0, key == KUp ? -1 : key == KDown ? 1 : 0);
}

/* ---------- the screens ---------- */
static void set_state(Game* g, State st) {
    g->st = st;
    g->tick = 0;
    g->sel = 0;
    g->page = 0;
    g->shake = 0;
}
/* a level starts with its cards: the world (before its first level), then the level or the boss */
static void start_level(Game* g, int lv) {
    level_load(g, lv);
    set_state(g, StCard);
    g->card = lv % PER_WORLD == 0 ? 0 : 1;
}
/* the tip on the level card, if this level brings something new */
static const char* card_tip(const Game* g) {
    int world = g->lv / PER_WORLD;
    if(g->lv == 0 && g->save.stars[0] == 0) return "EAT ALL THE VEGETABLES. THEN THE GOAL APPEARS: PUSH THE BOULDER ONTO IT.";
    if(g->ncrit > 0 && !g->boss) {
        if(!(g->save.tips & 64)) return "CRITTERS WALK THEIR DOTTED ROUTE. TOUCH ONE AND THE LEVEL STARTS AGAIN!";
        if(!(g->save.tips & (1 << world))) return critter_tips[world];
    }
    return NULL;
}
static void card_done(Game* g) {
    if(g->card == 0) {
        g->card = 1;
        g->tick = 0;
        return;
    }
    if(g->ncrit > 0 && !g->boss) {
        int world = g->lv / PER_WORLD;
        if(!(g->save.tips & 64))
            g->save.tips |= 64;
        else
            g->save.tips |= (uint8_t)(1 << world);
    }
    set_state(g, StPlay);
}
static void toggle_sound(Game* g) {
    g->save.sound = !g->save.sound;
    save_write(g);
}
static void toggle_debug(Game* g) {
    if(!g->debug) {
        g->kept = g->save;
        g->debug = true;
    } else {
        uint8_t snd = g->save.sound;
        g->save = g->kept;
        g->save.sound = snd;
        g->debug = false;
    }
    sound(g, SndTreasure);
}

static void update_play(Game* g, uint8_t hit) {
    if(g->toast_t > 0) g->toast_t--;
    if(g->shake > 0) g->shake--;
    if(g->defeat_t > 0) { /* caught: a moment later the level (or the whole boss fight) starts again */
        if(--g->defeat_t == 0) {
            level_load(g, g->lv);
            say(g, g->boss ? "BOSS BACK AT FULL STRENGTH!" : "CAUGHT! TRY AGAIN.");
        }
        return;
    }
    if(g->win_t > 0) {
        if(--g->win_t == 0) {
            win_store(g);
            set_state(g, StWin);
        }
        return;
    }
    if(hit & KBack) {
        set_state(g, StPause);
        sound(g, SndBack);
        return;
    }
    if(g->anim > 0) g->anim--;
    if(g->chill > 0) g->chill--;
    if(g->goals_t > 0) g->goals_t--;
    if(g->moves > 0 || g->boss) g->clock += g->save.pig == 4 ? 17 : 20; /* Pepper's clock runs slower */
    bool blocked = g->bstage == BDropping || g->bstage == BFiring || g->bstage == BDown;
    /* the newest arrow that is still held walks on; a tap during a step is kept for the next one */
    uint8_t dirs = hit & KDirs;
    if(dirs) {
        uint8_t key = dirs & KLeft ? KLeft : dirs & KRight ? KRight : dirs & KUp ? KUp : KDown;
        g->dir_key = key;
        g->queued = key;
        g->repeat_t = g->save.pig == 1 || g->save.pig == 4 ? 6 : 8;
    }
    if(!(g->keys_down & g->dir_key)) g->dir_key = 0;
    if(blocked)
        g->queued = 0;
    else if(g->anim == 0 && g->chill == 0) {
        if(g->queued) {
            go(g, g->queued);
            g->queued = 0;
        } else if(g->dir_key && --g->repeat_t <= 0) {
            go(g, g->dir_key);
            g->repeat_t = g->save.pig == 1 || g->save.pig == 4 ? 4 : g->save.pig == 3 ? 6 : 5;
        }
    }
    if(g->defeat_t > 0 || g->win_t > 0) return;
    if(g->bstage != BDown) {
        crit_tick(g);
        if(crit_touches(g)) defeat(g);
    }
    if(g->boss && g->defeat_t == 0) boss_tick(g);
}

static void menu_move(Game* g, uint8_t hit, int n) {
    if(hit & KUp) g->sel = (g->sel + n - 1) % n;
    if(hit & KDown) g->sel = (g->sel + 1) % n;
    if(hit & (KUp | KDown)) sound(g, SndMenu);
}
static int first_free_world(const Game* g, int world, int dir) {
    for(int w = world + dir; w >= 0 && w < WORLD_COUNT; w += dir)
        if(playable(g, w * PER_WORLD)) return w;
    return world;
}
static void update(Game* g, uint8_t hit) {
    switch(g->st) {
    case StStudio:
        if(g->tick > 80 || (hit && g->tick > 5)) set_state(g, StTitle);
        break;
    case StTitle:
        if(hit & KDirs) { /* the secret keys for debug mode */
            uint8_t key = hit & KUp ? KUp : hit & KDown ? KDown : hit & KLeft ? KLeft : KRight;
            g->konami = key == konami[g->konami] ? g->konami + 1 : key == konami[0] ? 1 : 0;
            if(g->konami == 8) {
                g->konami = 0;
                toggle_debug(g);
            }
        }
        if(hit & KOk) {
            set_state(g, StMenu);
            sound(g, SndOk);
        } else if(hit & KBack)
            g->quit = true;
        break;
    case StMenu:
        menu_move(g, hit, 6);
        if(hit & KBack) {
            set_state(g, StTitle);
            sound(g, SndBack);
        } else if(hit & KOk) {
            int sel = g->sel;
            sound(g, SndOk);
            if(sel == 0)
                start_level(g, frontier(g));
            else if(sel == 1) {
                set_state(g, StLevels);
                g->sel = frontier(g);
            } else if(sel == 2) {
                set_state(g, StPigs);
                g->sel = g->save.pig;
            } else if(sel == 3)
                set_state(g, StHelp);
            else if(sel == 4)
                toggle_sound(g);
            else
                set_state(g, StCredits);
        }
        break;
    case StLevels: {
        int world = g->sel / PER_WORLD, i = g->sel % PER_WORLD, to = g->sel;
        if(hit & KLeft) {
            if(i % 6 > 0)
                to = g->sel - 1;
            else if(first_free_world(g, world, -1) != world)
                to = first_free_world(g, world, -1) * PER_WORLD + i + 5;
        }
        if(hit & KRight) {
            if(i % 6 < 5)
                to = g->sel + 1;
            else if(first_free_world(g, world, 1) != world)
                to = first_free_world(g, world, 1) * PER_WORLD + i - 5;
        }
        if(hit & (KUp | KDown)) to = world * PER_WORLD + (i + 6) % PER_WORLD;
        if(to != g->sel) {
            g->sel = to;
            sound(g, SndMenu);
        }
        if(hit & KBack) {
            set_state(g, StMenu);
            g->sel = 1;
            sound(g, SndBack);
        } else if(hit & KOk) {
            if(playable(g, g->sel)) {
                sound(g, SndOk);
                start_level(g, g->sel);
            } else
                sound(g, SndBump);
        }
        break;
    }
    case StPigs:
        if(hit & (KLeft | KRight)) {
            int dir = hit & KLeft ? PIG_COUNT - 1 : 1;
            do
                g->sel = (g->sel + dir) % PIG_COUNT;
            while(!pig_free(g, g->sel));
            sound(g, SndMenu);
        }
        if(hit & KOk) {
            g->save.pig = (uint8_t)g->sel;
            save_write(g);
            sound(g, SndOk);
        }
        if(hit & (KOk | KBack)) {
            if(!(hit & KOk)) sound(g, SndBack);
            set_state(g, StMenu);
            g->sel = 2;
        }
        break;
    case StHelp:
        if((hit & (KRight | KOk)) && g->page < 3) {
            g->page++;
            sound(g, SndMenu);
        } else if((hit & KLeft) && g->page > 0) {
            g->page--;
            sound(g, SndMenu);
        } else if(hit & (KBack | KOk)) {
            set_state(g, StMenu);
            g->sel = 3;
            sound(g, SndBack);
        }
        break;
    case StCredits:
        if(g->keys_down & KOk) g->tick += 3; /* hold OK to go faster */
        if((hit & KBack) || (int)g->tick > (CREDIT_LINES * 9 + H + 20) * 3) {
            set_state(g, StMenu);
            g->sel = 5;
        }
        break;
    case StCard:
        if((hit && g->tick > 6) || (g->card == 1 && !g->boss && !card_tip(g) && g->tick > 50)) card_done(g);
        break;
    case StPlay:
        update_play(g, hit);
        break;
    case StPause:
        menu_move(g, hit, 5);
        if(hit & KBack) {
            set_state(g, StPlay);
            sound(g, SndBack);
        } else if(hit & KOk) {
            int sel = g->sel;
            sound(g, SndOk);
            if(sel == 0)
                set_state(g, StPlay);
            else if(sel == 1) { /* restart: the level, or in a boss fight this round */
                if(g->boss && g->bstage != BDown && g->bstage != BNone)
                    boss_start_phase(g, true);
                else if(!g->boss)
                    level_load(g, g->lv);
                set_state(g, StPlay);
            } else if(sel == 2) {
                int lv = g->lv;
                set_state(g, StLevels);
                g->sel = lv;
            } else if(sel == 3) {
                toggle_sound(g);
                g->sel = 3;
            } else
                set_state(g, StMenu);
        }
        break;
    case StWin:
        if(g->tick < 12) break;
        if(hit & KOk) {
            sound(g, SndOk);
            if(g->card >= 3) {
                set_state(g, StRescue);
                sound(g, SndRescue);
            } else if(g->lv == LEVEL_COUNT - 1)
                set_state(g, StEnding);
            else
                start_level(g, g->lv + 1);
        } else if(hit & KBack) {
            int lv = g->lv;
            set_state(g, StLevels);
            g->sel = lv;
            sound(g, SndBack);
        }
        break;
    case StRescue:
        if((hit & KOk) && g->tick > 45) {
            sound(g, SndOk);
            start_level(g, g->lv + 1);
        }
        break;
    case StEnding:
        if((hit & KOk) && g->tick > 30) set_state(g, StCredits);
        break;
    }
}

/* ---------- drawing the screens ---------- */
static void draw_stars(Game* g, int x, int y, int n, bool big) {
    for(int i = 0; i < 3; i++) spr(g, (big ? SP_STAR : SP_MINISTAR) + (i < n ? 0 : 1), x + i * (big ? 11 : 6), y, false);
}
static void draw_time(Game* g, uint32_t clock, int x, int y, bool centre) {
    char buf[12];
    uint32_t sec = clock / 600;
    snprintf(buf, sizeof(buf), "%u:%02u", (unsigned)(sec / 60), (unsigned)(sec % 60));
    if(centre)
        ctxt(g, buf, x, y, 1, 1);
    else
        txt(g, buf, x, y, 1, 1);
}
static int piece(const Game* g, int id) {
    return id + (g->small ? SP_SMALL : 0);
}
/* a boulder that is still sliding into its cell */
static bool sliding(const Game* g, int b) {
    return b >= 0 && b == g->anim_b && g->anim > 0;
}
static void draw_board(Game* g) {
    int T = g->T, world = g->lv / PER_WORLD;
    memcpy(g->fb, g->bg, sizeof(g->fb));
    /* the routes of the critters: a dot on every cell (the jewel beetle leaves none) */
    if(g->trait != TrTrackless)
        for(int i = 0; i < g->ncrit; i++)
            for(int k = 0; k < g->crit[i].n; k++) {
                int x = g->crit[i].xy[k * 2], y = g->crit[i].xy[k * 2 + 1];
                box(g, cell_x(g, x) + T / 2 - 1, cell_y(g, y) + T / 2 - 1, 2, 2, 1);
            }
    for(int y = 1; y < g->lh - 1; y++)
        for(int x = 1; x < g->lw - 1; x++) {
            int i = y * MAXW + x, x0 = cell_x(g, x), y0 = cell_y(g, y);
            char c = g->cells[i], it = g->items[i];
            if(c == 'G' && g->veg_left == 0 && !(g->goals_t & 4)) spr(g, piece(g, SP_L_GOAL), x0, y0, false);
            if(c == 'K') {
                int b = boulder_at(g, x, y);
                spr(g, piece(g, b >= 0 && !sliding(g, b) ? SP_L_CAT_ON : SP_L_CAT), x0, y0, false);
            }
            if(c == 'T') {
                spr(g, piece(g, SP_L_BUTTON), x0, y0, false);
                if(g->boss && g->bstage == BPlaying && cat_loaded(g) == g->boss->ncat && (g->tick & 4)) box(g, x0, y0, T, T, 2);
            }
            if(it) {
                int id = it == 'c' ? SP_L_CARROT : it == 'v' ? SP_L_LETTUCE : it == 'r' ? SP_L_PEPPER : it == 'w' ? SP_L_WATER : SP_L_GEM;
                spr(g, piece(g, id), x0, y0, false);
                /* Yzma's nose: vegetables and treasures sparkle */
                if(g->save.pig == 0 && (g->tick + (uint32_t)i * 7) % 40 < 4) {
                    px(g, x0 + T - 2, y0, 2);
                    px(g, x0 + T - 1, y0 + 1, 2);
                    px(g, x0 + T - 3, y0 + 1, 2);
                    px(g, x0 + T - 2, y0 + 2, 2);
                } else if(it == 'R' && (g->tick & 16))
                    px(g, x0 + T / 2, y0 + T / 2 - 1, 2);
            }
        }
    /* shadows where the boss's boulders are about to land */
    if(g->bstage == BDropping && g->btimer < 21 && (g->btimer & 2)) {
        const uint8_t* d = boss_drop_set(g);
        for(int i = 0; i < g->boss->ncat; i++) spr(g, piece(g, SP_L_SHADOW), cell_x(g, d[i * 2]), cell_y(g, d[i * 2 + 1]), false);
    }
    int slide = g->anim * T / ANIM;
    for(int i = 0; i < g->nb; i++) {
        int x = g->bx[i], y = g->by[i], x0 = cell_x(g, x), y0 = cell_y(g, y);
        char c = g->cells[y * MAXW + x];
        if(sliding(g, i)) {
            x0 -= g->anim_dx * slide;
            y0 -= g->anim_dy * slide;
        } else if(c == 'K')
            continue; /* drawn as a loaded catapult */
        spr(g, piece(g, c == 'G' && g->veg_left == 0 ? SP_L_BOULDER_GOAL : SP_L_BOULDER), x0, y0, false);
        /* Zoef's calm eye: a boulder stuck in a corner, away from a goal, gets a mark */
        if(g->save.pig == 3 && !g->boss && c != 'G' && (is_wall(g, x - 1, y) || is_wall(g, x + 1, y)) &&
           (is_wall(g, x, y - 1) || is_wall(g, x, y + 1)) && g->anim == 0)
            box(g, x0 + T / 2 - 1, y0 + T / 2 - 1, 2, 2, 0);
    }
    for(int i = 0; i < g->ncrit; i++) {
        const Critter* c = &g->crit[i];
        int x0 = cell_x(g, c->cx), y0 = cell_y(g, c->cy);
        if(c->step >= 0) {
            int left = (g->step_len - c->step) * T / g->step_len;
            x0 -= (c->cx - c->fx) * left;
            y0 -= (c->cy - c->fy) * left;
            if(g->trait == TrHopper) y0 -= c->step < g->step_len / 2 ? 2 : 1; /* the frog hops */
        }
        spr(g, piece(g, SP_L_FROG + world_critter[world]), x0, y0, (c->face < 0) != (c->step >= 0 && (c->step & 4)));
    }
    { /* the guinea pig */
        int x0 = cell_x(g, g->px) - g->anim_dx * (g->anim > 0 ? slide : 0), y0 = cell_y(g, g->py) - g->anim_dy * (g->anim > 0 ? slide : 0);
        int id = SP_PIG + g->save.pig * 4 + (g->small ? 2 : 0) + ((g->moves & 1) ? 1 : 0);
        if(g->win_t > 0 && (g->win_t & 4)) y0 -= 2; /* a happy hop */
        if(g->defeat_t == 0 || (g->defeat_t & 2)) spr(g, id, x0, y0, g->face < 0);
        if(g->chill > 0) spr(g, SP_SNOW, x0 + (T - 5) / 2, y0 - 6 < 0 ? y0 + T : y0 - 6, false);
    }
    /* the tiles the boss is about to slam blink; at the strike they flash */
    if(g->bwarn > 0 || g->bflash > 0)
        for(int y = 1; y < g->lh - 1; y++)
            for(int x = 1; x < g->lw - 1; x++) {
                if(!g->slam[y * MAXW + x]) continue;
                int x0 = cell_x(g, x), y0 = cell_y(g, y);
                if(g->bflash > 0)
                    box(g, x0, y0, T, T, 2);
                else if(g->bwarn > 30 ? (g->tick & 8) : (g->tick & 2))
                    for(int j = 0; j < T; j++)
                        for(int i = (j & 1); i < T; i += 2) px(g, x0 + i, y0 + j, 2);
                else
                    frame(g, x0, y0, T, T, 2);
            }
}
static void draw_hud(Game* g) {
    char buf[16];
    int world = g->lv / PER_WORLD;
    box(g, HUD_X, 0, HUD_W, H, 0);
    box(g, HUD_X, 0, HUD_W, 9, 1);
    snprintf(buf, sizeof(buf), "%d-%02d", world + 1, g->lv % PER_WORLD + 1);
    ctxt(g, buf, HUD_C + 1, 2, 1, 0);
    if(g->boss) {
        int ox = g->bhit > 0 ? (int)(g->tick & 2) - 1 : 0, sink = g->bstage == BDown ? g->btimer / 4 : 0;
        if(sink < 22) {
            spr(g, SP_BOSS + world, HUD_C - 13 + ox, 11 + sink, false);
            box(g, HUD_X, 33, HUD_W, 22, 0);
        }
        if(g->bhit > 0 && (g->bhit & 2)) box(g, HUD_C - 14, 10, 30, 23, 2);
        for(int i = 0; i < 3; i++) spr(g, i < g->bhp ? SP_HEART : SP_HEART0, HUD_C - 10 + i * 7, 35, false);
        snprintf(buf, sizeof(buf), "LOAD %d/%d", g->bstage == BFiring || g->bstage == BDown ? 0 : cat_loaded(g), g->boss->ncat);
        ctxt(g, buf, HUD_C + 1, 43, 1, 1);
        ctxt(g, "MOVES", HUD_C + 1, 51, 1, 1);
        snprintf(buf, sizeof(buf), "%d", g->moves);
        ctxt(g, buf, HUD_C + 1, 58, 1, 1);
        return;
    }
    /* what is left to eat, or how many boulders are home */
    if(g->veg_left > 0) {
        spr(g, SP_L_CARROT, HUD_X + 6, 11, false);
        snprintf(buf, sizeof(buf), "X%d", g->veg_left);
        txt(g, buf, HUD_X + 17, 13, 1, 1);
    } else {
        int goals = 0, home = 0;
        for(int i = 0; i < g->lh * MAXW; i++)
            if(g->cells[i] == 'G') {
                goals++;
                if(boulder_at(g, i % MAXW, i / MAXW) >= 0) home++;
            }
        spr(g, SP_L_BOULDER_GOAL, HUD_X + 4, 11, false);
        snprintf(buf, sizeof(buf), "%d/%d", home, goals);
        txt(g, buf, HUD_X + 15, 13, 1, 1);
    }
    ctxt(g, "MOVES", HUD_C + 1, 22, 1, 1);
    snprintf(buf, sizeof(buf), "%d", g->moves);
    ctxt(g, buf, HUD_C + 1, 29, 2, 1);
    if(g->timed) {
        ctxt(g, "TIME", HUD_C + 1, 42, 1, 1);
        draw_time(g, g->clock, HUD_C + 1, 48, true);
    }
    draw_stars(g, HUD_C - 8, 57, stars_now(g), false);
}
/* the boss's boulders on their way from the catapults to the boss */
static void draw_flights(Game* g) {
    if(g->bstage != BFiring || g->btimer >= FIRE_T) return;
    for(int i = 0; i < g->boss->ncat; i++) {
        int x1 = cell_x(g, g->boss->cat[i * 2]), y1 = cell_y(g, g->boss->cat[i * 2 + 1]), t = g->btimer;
        int x = x1 + (HUD_C - 4 - x1) * t / FIRE_T, y = y1 + (16 - y1) * t / FIRE_T - (t * (FIRE_T - t)) / 12;
        spr(g, piece(g, SP_L_BOULDER), x, y, false);
    }
}
static void draw_toast(Game* g) {
    if(g->toast_t <= 0) return;
    /* out of the guinea pig's way */
    int y = cell_y(g, g->py) > 36 ? 0 : H - 9;
    bar(g, g->toast, y);
}
static void draw_debug(Game* g) {
    if(!g->debug) return;
    box(g, 0, 0, 21, 7, 0);
    txt(g, "DEBUG", 1, 1, 1, 1);
}
static void draw_level_card(Game* g) {
    char buf[40];
    int world = g->lv / PER_WORLD, stage = g->lv % PER_WORLD + 1;
    if(g->card == 0) { /* the world */
        snprintf(buf, sizeof(buf), "WORLD %d", world + 1);
        bar(g, buf, 0);
        ctxt(g, world_names[world], W / 2, 13, 2, 1);
        wrap(g, world_lines[world], W / 2, 28, 31, 1, true);
        if(g->tick & 16) ctxt(g, "OK", W / 2, 58, 1, 1);
        return;
    }
    if(g->boss) {
        snprintf(buf, sizeof(buf), "WORLD %d - BOSS", world + 1);
        bar(g, buf, 0);
        spr(g, SP_BOSS + world, 3, 11, false);
        int y = wrap(g, boss_names[world], 35, 12, 22, 1, false);
        if(g->boss->captive) {
            snprintf(buf, sizeof(buf), "%s IS LOCKED IN A CAGE!", pig_names[g->boss->captive + 2]);
            wrap(g, buf, 35, y + 2, 22, 1, false);
        }
        wrap(g, "LOAD EVERY CATAPULT WITH A BOULDER, THEN STEP ON THE BUTTON. BLINKING TILES GET SLAMMED!", 1, 36, 31, 1, false);
        if(g->tick & 16) txt(g, "OK", W - 9, 58, 1, 1);
        return;
    }
    snprintf(buf, sizeof(buf), "%s %d-%02d", world_names[world], world + 1, stage);
    bar(g, buf, 0);
    const char* tip = card_tip(g);
    int pig = g->save.pig, hop = (g->tick % 20) < 4 ? 1 : 0;
    spr(g, SP_PIGBIG + pig, 49, (tip ? 12 : 18) - hop, false);
    ctxt(g, pig_lines[pig * 4 + (g->lv * 7 + pig) % 4], W / 2, tip ? 31 : 40, 1, 1);
    if(tip) {
        box(g, 0, 38, W, 1, 1);
        wrap(g, tip, W / 2, 42, 31, 1, true);
    }
}
static void draw_title(Game* g) {
    ctxt(g, "GUINEA PIG", W / 2, 2, 2, 1);
    ctxt(g, "BOULDER GARDEN", W / 2, 15, 2, 1);
    int bob = (g->tick % 30) < 4 ? 1 : 0;
    box(g, 0, 49, W, 1, 1);
    spr(g, SP_PIGBIG + g->save.pig, 30, 33 - bob, false);
    spr(g, SP_BIGBOULDER, 61, 35, false);
    spr(g, SP_L_CARROT, 84, 40, false);
    spr(g, SP_L_LETTUCE, 96, 40, false);
    spr(g, SP_L_PEPPER, 108, 40, false);
    for(int x = 2; x < W; x += 9) px(g, x + (x * 7) % 5, 51 + (x * 3) % 2, 1);
    if(g->tick & 16) ctxt(g, "PRESS OK", W / 2, 56, 1, 1);
    txt(g, "FLIPPER ZERO", 1, 27, 1, 1);
}
static void draw_menu(Game* g) {
    char buf[24];
    int next = frontier(g);
    bar(g, "GUINEA PIG BOULDER GARDEN", 0);
    for(int i = 0; i < 6; i++) {
        const char* t = buf;
        if(i == 0)
            snprintf(buf, sizeof(buf), "PLAY %d-%02d", next / PER_WORLD + 1, next % PER_WORLD + 1);
        else if(i == 4)
            snprintf(buf, sizeof(buf), "SOUND: %s", g->save.sound ? "ON" : "OFF");
        else
            t = i == 1 ? "LEVELS" : i == 2 ? "GUINEA PIG" : i == 3 ? "HOW TO PLAY" : "CREDITS";
        if(i == g->sel) box(g, 2, 11 + i * 9, 76, 9, 1);
        txt(g, t, 6, 13 + i * 9, 1, i == g->sel ? 0 : 1);
    }
    spr(g, SP_PIGBIG + g->save.pig, 89, 14, false);
    ctxt(g, pig_names[g->save.pig], 104, 34, 1, 1);
    spr(g, SP_MINISTAR, 86, 44, false);
    snprintf(buf, sizeof(buf), "%d/%d", count_stars(g), LEVEL_COUNT * 3);
    txt(g, buf, 94, 44, 1, 1);
    spr(g, SP_S_GEM, 86, 52, false);
    snprintf(buf, sizeof(buf), "%d/%d", count_relics(g), LEVEL_COUNT / 3);
    txt(g, buf, 94, 53, 1, 1);
}
static void draw_levels(Game* g) {
    char buf[40];
    int world = g->sel / PER_WORLD;
    snprintf(buf, sizeof(buf), "%d %s", world + 1, world_names[world]);
    bar(g, buf, 0);
    if(first_free_world(g, world, -1) != world) spr_c(g, SP_ARROW_L, 2, 2, 0);
    if(first_free_world(g, world, 1) != world) spr_c(g, SP_ARROW_R, W - 5, 2, 0);
    for(int i = 0; i < PER_WORLD; i++) {
        int lv = world * PER_WORLD + i, x = 4 + (i % 6) * 20, y = 11 + (i / 6) * 22;
        frame(g, x, y, 19, 21, 1);
        if(!playable(g, lv))
            spr(g, SP_LOCK, x + 7, y + 7, false);
        else {
            if(i == PER_WORLD - 1)
                spr(g, SP_SKULL, x + 6, y + 3, false);
            else {
                snprintf(buf, sizeof(buf), "%d", i + 1);
                ctxt(g, buf, x + 10, y + 4, 1, 1);
            }
            for(int k = 0; k < 3; k++) spr(g, k < g->save.stars[lv] ? SP_MINISTAR : SP_MINISTAR0, x + 1 + k * 6, y + 13, false);
        }
        if(lv == g->sel) box(g, x + 1, y + 1, 17, 19, 2);
    }
    /* about the chosen level */
    int lv = g->sel;
    if(!playable(g, lv))
        txt(g, "CLEAR THE LEVEL BEFORE IT FIRST", 2, 57, 1, 1);
    else {
        if(lv % PER_WORLD == PER_WORLD - 1)
            snprintf(buf, sizeof(buf), "BOSS: %s", boss_names[world]);
        else if(g->save.stars[lv])
            snprintf(buf, sizeof(buf), "PAR %d  BEST %d", level_defs[lv].par, g->save.best[lv]);
        else
            snprintf(buf, sizeof(buf), "PAR %d", level_defs[lv].par);
        txt(g, buf, 2, 57, 1, 1);
        if(lv % 3 == 2) { /* a treasure hides here: found or not */
            spr(g, SP_S_GEM, W - 8, 56, false);
            if(!(g->save.relics & (1u << (lv / 3)))) txt(g, "?", W - 13, 57, 1, 1);
        }
    }
}
static void draw_pigs(Game* g) {
    int pig = g->sel, n = 0;
    for(int i = 0; i < PIG_COUNT; i++)
        if(pig_free(g, i)) n++;
    bar(g, "GUINEA PIG", 0);
    spr(g, SP_PIGBIG + pig, 6, 11 - ((g->tick % 24) < 4 ? 1 : 0), false);
    txt(g, pig_names[pig], 42, 11, 2, 1);
    if(pig == g->save.pig) txt(g, "YOUR GUINEA PIG", 42, 22, 1, 1);
    wrap(g, pig_about[pig], 2, 29, 31, 1, false);
    box(g, 2, 43, tw(pig_skill[pig], 1) + 4, 7, 1);
    txt(g, pig_skill[pig], 4, 44, 1, 0);
    wrap(g, pig_skilltext[pig], 2, 52, 31, 1, false);
    if(n > 1) {
        spr_c(g, SP_ARROW_L, 2, 2, 0);
        spr_c(g, SP_ARROW_R, W - 5, 2, 0);
    }
}
static void draw_help(Game* g) {
    char buf[16];
    static const uint8_t icons[4][4] = {
        {SP_L_CARROT, SP_L_LETTUCE, SP_L_WATER, SP_L_BOULDER_GOAL},
        {SP_L_BOULDER, SP_STAR, SP_STAR, SP_STAR},
        {SP_L_FROG, SP_L_CRAB, SP_L_SCARAB, SP_L_JEWEL},
        {SP_L_CAT, SP_L_CAT_ON, SP_L_BUTTON, SP_SKULL},
    };
    snprintf(buf, sizeof(buf), "HOW TO PLAY %d/4", g->page + 1);
    bar(g, buf, 0);
    for(int i = 0; i < 4; i++) spr(g, icons[g->page][i], 40 + i * 13, 12, false);
    wrap(g, help_text[g->page], W / 2, 25, 31, 1, true);
    if(g->page > 0) spr_c(g, SP_ARROW_L, 2, 2, 0);
    if(g->page < 3) spr_c(g, SP_ARROW_R, W - 5, 2, 0);
}
static void draw_credits(Game* g) {
    int scroll = (int)g->tick / 3;
    for(int i = 0; i < CREDIT_LINES; i++) {
        int y = H + i * 9 - scroll;
        const char* t = credits_text[i];
        if(y < -8 || y >= H) continue;
        if(t[0] == '@') { /* a guinea pig and its name */
            int pig = t[1] - '0';
            spr(g, SP_PIG + pig * 4 + ((g->tick >> 3) & 1), 40, y - 2, false);
            txt(g, pig_names[pig], 54, y, 1, 1);
        } else if(t[0] == '#') { /* a world and its boss */
            char buf[48];
            int w = t[1] - '0';
            snprintf(buf, sizeof(buf), "%s: %s", world_names[w], boss_names[w]);
            ctxt(g, buf, W / 2, y, 1, 1);
        } else
            ctxt(g, t, W / 2, y, 1, 1);
    }
}
static void draw_pause(Game* g) {
    char buf[16];
    box(g, 28, 5, 72, 54, 0);
    frame(g, 28, 5, 72, 54, 1);
    frame(g, 30, 7, 68, 50, 1);
    for(int i = 0; i < 5; i++) {
        const char* t = i == 0 ? "RESUME" : i == 1 ? (g->boss ? "RESTART ROUND" : "RESTART") : i == 2 ? "LEVELS" : i == 4 ? "QUIT" : buf;
        snprintf(buf, sizeof(buf), "SOUND: %s", g->save.sound ? "ON" : "OFF");
        if(i == g->sel) box(g, 33, 10 + i * 9, 62, 9, 1);
        ctxt(g, t, W / 2, 12 + i * 9, 1, i == g->sel ? 0 : 1);
    }
}
static void draw_win(Game* g) {
    char buf[40];
    int world = g->lv / PER_WORLD, shown = (int)g->tick / 8;
    if(g->boss)
        snprintf(buf, sizeof(buf), "%s DEFEATED!", boss_names[world]);
    else
        snprintf(buf, sizeof(buf), "LEVEL %d-%02d CLEAR!", world + 1, g->lv % PER_WORLD + 1);
    bar(g, buf, 0);
    draw_stars(g, 50, 12, shown < g->stars_won ? shown : g->stars_won, true);
    snprintf(buf, sizeof(buf), "MOVES %d  PAR %d", g->moves, g->par);
    ctxt(g, buf, W / 2, 23, 1, 1);
    if(g->timed) {
        uint32_t t3 = level_defs[g->lv].par_time;
        uint32_t sec = g->clock / 600;
        snprintf(buf, sizeof(buf), "TIME %u:%02u  PAR %u:%02u", (unsigned)(sec / 60), (unsigned)(sec % 60), (unsigned)(t3 / 60), (unsigned)(t3 % 60));
        ctxt(g, buf, W / 2, 30, 1, 1);
    }
    if(g->got_relic) {
        snprintf(buf, sizeof(buf), "%s%s", treasure_names[world], g->new_relic ? " FOUND!" : "");
        int w = tw(buf, 1) + 10;
        spr(g, SP_L_GEM, (W - w) / 2, 36, false);
        txt(g, buf, (W - w) / 2 + 10, 38, 1, 1);
    } else if(g->new_best)
        ctxt(g, "NEW BEST!", W / 2, 38, 1, 1);
    spr(g, SP_PIGBIG + g->save.pig, 4, 46 - ((g->tick % 12) < 4 ? 2 : 0), false);
    txt(g, "OK: NEXT", 92, 49, 1, 1);
    txt(g, "BACK: LEVELS", 76, 57, 1, 1);
}
static void draw_rescue(Game* g) {
    char buf[80];
    int pig = g->card, lift = (int)g->tick < 15 ? 0 : ((int)g->tick - 15) * 2;
    spr(g, SP_PIGBIG + pig, 49, 14 - (lift > 24 && (g->tick % 12) < 4 ? 2 : 0), false);
    if(lift < 24) { /* the cage lifts off */
        for(int x = 46; x <= 82; x += 4) box(g, x, 11 - lift, 1, 22, 1);
        box(g, 46, 11 - lift, 37, 1, 1);
        box(g, 46, 32 - lift, 37, 1, 1);
    }
    bar(g, "A FRIEND IS FREE!", 0);
    ctxt(g, pig_names[pig], W / 2, 32, 2, 1);
    snprintf(buf, sizeof(buf), "%s JOINS THE TEAM! CHOOSE GUINEA PIG IN THE MENU TO PLAY AS %s.", pig_names[pig], pig_names[pig]);
    wrap(g, buf, W / 2, 44, 31, 1, true);
}
static void draw_ending(Game* g) {
    bar(g, "THE GARDEN IS SAFE!", 0);
    for(int i = 0; i < PIG_COUNT; i++) {
        int hop = ((g->tick + (uint32_t)i * 5) % 20) < 5 ? 2 : 0;
        spr(g, SP_PIG + i * 4 + ((g->tick >> 3) & 1), 30 + i * 15, 16 - hop, false);
    }
    box(g, 20, 25, 88, 1, 1);
    wrap(g, "ALL SIX BOSSES ARE BEATEN AND ALL FIVE GUINEA PIGS ARE HOME. THANK YOU FOR PLAYING!", W / 2, 31, 31, 1, true);
    if(g->tick & 16) ctxt(g, "OK", W / 2, 58, 1, 1);
}
static void draw_studio(Game* g) {
    static const int8_t stop[3] = {44, 60, 76};
    ctxt(g, "INVICT", W / 2, 8, 3, 1);
    ctxt(g, "GAME STUDIO", W / 2, 27, 1, 1);
    box(g, 30, 52, 68, 1, 1);
    for(int i = 0; i < 3; i++) { /* Yzma, Chicha and Kronk come and have a look */
        int x = -12 - i * 14 + (int)g->tick * 2;
        bool there = x >= stop[2 - i];
        if(there) x = stop[2 - i];
        spr(g, SP_PIG + i * 4 + (there ? 0 : (g->tick >> 2) & 1), x, 44 - (there && ((g->tick + (uint32_t)i * 4) % 16) < 3 ? 1 : 0), false);
    }
}
/* move the whole picture one pixel (dx and dy are -1, 0 or 1) */
static void fb_shift(Game* g, int dx, int dy) {
    const int rb = W / 8;
    if(dy > 0) {
        memmove(g->fb + rb, g->fb, (size_t)(rb * (H - 1)));
        memset(g->fb, 0, (size_t)rb);
    } else if(dy < 0) {
        memmove(g->fb, g->fb + rb, (size_t)(rb * (H - 1)));
        memset(g->fb + rb * (H - 1), 0, (size_t)rb);
    }
    for(int y = 0; dx && y < H; y++) {
        uint8_t* r = g->fb + y * rb;
        if(dx > 0)
            for(int i = rb - 1; i >= 0; i--) r[i] = (uint8_t)((r[i] << 1) | (i > 0 ? r[i - 1] >> 7 : 0));
        else
            for(int i = 0; i < rb; i++) r[i] = (uint8_t)((r[i] >> 1) | (i < rb - 1 ? (r[i + 1] & 1) << 7 : 0));
    }
}
static void render(Game* g) {
    if(g->st == StPlay || g->st == StPause) {
        draw_board(g);
        draw_hud(g);
        draw_flights(g);
        draw_toast(g);
        if(g->st == StPause) draw_pause(g);
    } else {
        memset(g->fb, 0, sizeof(g->fb));
        switch(g->st) {
        case StStudio:
            draw_studio(g);
            break;
        case StTitle:
            draw_title(g);
            break;
        case StMenu:
            draw_menu(g);
            break;
        case StLevels:
            draw_levels(g);
            break;
        case StPigs:
            draw_pigs(g);
            break;
        case StHelp:
            draw_help(g);
            break;
        case StCredits:
            draw_credits(g);
            break;
        case StCard:
            draw_level_card(g);
            break;
        case StWin:
            draw_win(g);
            break;
        case StRescue:
            draw_rescue(g);
            break;
        case StEnding:
            draw_ending(g);
            break;
        default:
            break;
        }
    }
    draw_debug(g);
    if(g->shake > 0) { /* the whole picture shakes when the boss slams */
        int dx = rnd_n(g, 3) - 1, dy = rnd_n(g, 3) - 1;
        fb_shift(g, dx, dy);
    }
}
/* one frame: the keys pressed since the last one, the game, the picture */
static void game_frame(Game* g) {
    uint8_t hit = g->keys_hit;
    g->keys_hit = 0;
    g->tick++;
    update(g, hit);
    render(g);
}
static void game_init(Game* g, uint32_t seed) {
    g->rng = seed;
    g->st = StStudio;
    g->anim_b = -1;
    level_load(g, 0);
    set_state(g, StStudio);
}

/* ---------- the Flipper around it ---------- */
static void draw_cb(Canvas* c, void* ctx) {
    Game* g = ctx;
    if(furi_mutex_acquire(g->mutex, 25) != FuriStatusOk) return;
    canvas_clear(c);
    canvas_set_color(c, ColorBlack);
    canvas_draw_xbm(c, 0, 0, W, H, g->fb);
    furi_mutex_release(g->mutex);
}
static void input_cb(InputEvent* e, void* ctx) {
    FuriMessageQueue* q = ctx;
    AppEvent ev = {.type = EvInput, .input = *e};
    furi_message_queue_put(q, &ev, 0);
}
static void timer_cb(void* ctx) {
    FuriMessageQueue* q = ctx;
    AppEvent ev = {.type = EvTick};
    furi_message_queue_put(q, &ev, 0);
}

int32_t gpbg_app(void* p) {
    UNUSED(p);
    Game* g = malloc(sizeof(Game));
    memset(g, 0, sizeof(Game));
    g->mutex = furi_mutex_alloc(FuriMutexTypeNormal);
    save_load(g);
    game_init(g, furi_get_tick() * 2654435761u + 12345u);

    FuriMessageQueue* q = furi_message_queue_alloc(16, sizeof(AppEvent));
    ViewPort* vp = view_port_alloc();
    view_port_draw_callback_set(vp, draw_cb, g);
    view_port_input_callback_set(vp, input_cb, q);
    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, vp, GuiLayerFullscreen);
    NotificationApp* notif = furi_record_open(RECORD_NOTIFICATION);
    notification_message(notif, &sequence_display_backlight_enforce_on);

    FuriTimer* timer = furi_timer_alloc(timer_cb, FuriTimerTypePeriodic, q);
    uint32_t hz = furi_kernel_get_tick_frequency();
    furi_timer_start(timer, hz / FPS);

    /* 30 frames a second by the clock: a tick plays as many frames as there was time for */
    uint32_t last = furi_get_tick(), acc = 0;
    AppEvent ev;
    while(!g->quit) {
        if(furi_message_queue_get(q, &ev, FuriWaitForever) != FuriStatusOk) continue;
        bool redraw = false;
        furi_mutex_acquire(g->mutex, FuriWaitForever);
        if(ev.type == EvTick) {
            uint32_t now = furi_get_tick();
            acc += (now - last) * FPS;
            last = now;
            for(int n = 0; acc >= hz && n < MAX_CATCH_UP; n++) {
                game_frame(g);
                acc -= hz;
                redraw = true;
            }
            if(acc >= hz) acc = 0; /* too far behind: do not make up for it */
            if(g->snd) {
                if(g->save.sound) notification_message(notif, sounds[g->snd]);
                g->snd = SndNone;
            }
        } else {
            InputEvent* e = &ev.input;
            uint8_t key = e->key == InputKeyUp ? KUp : e->key == InputKeyDown ? KDown : e->key == InputKeyLeft ? KLeft :
                          e->key == InputKeyRight ? KRight : e->key == InputKeyOk ? KOk : 0;
            if(key && e->type == InputTypePress) {
                g->keys_down |= key;
                g->keys_hit |= key;
            } else if(key && e->type == InputTypeRelease)
                g->keys_down &= (uint8_t)~key;
            if(e->key == InputKeyBack) {
                if(e->type == InputTypeLong)
                    g->quit = true;
                else if(e->type == InputTypeShort)
                    g->keys_hit |= KBack;
            }
        }
        furi_mutex_release(g->mutex);
        if(redraw) view_port_update(vp);
    }

    furi_timer_stop(timer);
    furi_timer_free(timer);
    notification_message(notif, &sequence_display_backlight_enforce_auto);
    furi_record_close(RECORD_NOTIFICATION);
    gui_remove_view_port(gui, vp);
    view_port_free(vp);
    furi_record_close(RECORD_GUI);
    furi_message_queue_free(q);
    furi_mutex_free(g->mutex);
    free(g);
    return 0;
}
