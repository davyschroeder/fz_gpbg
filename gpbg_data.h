/* Levels, pictures and texts of Guinea Pig Boulder Garden. Made by tools/make_data.py: do not edit by hand. */
#pragma once
#include <stdint.h>

#define LEVEL_COUNT 72
#define WORLD_COUNT 6
#define PER_WORLD 12
#define PIG_COUNT 5
#define DROP_SETS 8

/* every picture: where its pixels start in spr_px, and its size */
typedef struct {
    uint16_t ofs;
    uint8_t w, h;
} Spr;
enum {
    SP_L_BOULDER,
    SP_L_BOULDER_GOAL,
    SP_L_GOAL,
    SP_L_CARROT,
    SP_L_LETTUCE,
    SP_L_PEPPER,
    SP_L_WATER,
    SP_L_GEM,
    SP_L_CAT,
    SP_L_CAT_ON,
    SP_L_BUTTON,
    SP_L_SHADOW,
    SP_L_PIG_A,
    SP_L_PIG_B,
    SP_L_FROG,
    SP_L_CRAB,
    SP_L_SCARAB,
    SP_L_ICEBEETLE,
    SP_L_JEWEL,
    SP_S_BOULDER,
    SP_S_BOULDER_GOAL,
    SP_S_GOAL,
    SP_S_CARROT,
    SP_S_LETTUCE,
    SP_S_PEPPER,
    SP_S_WATER,
    SP_S_GEM,
    SP_S_CAT,
    SP_S_CAT_ON,
    SP_S_BUTTON,
    SP_S_SHADOW,
    SP_S_PIG_A,
    SP_S_PIG_B,
    SP_S_FROG,
    SP_S_CRAB,
    SP_S_SCARAB,
    SP_S_ICEBEETLE,
    SP_S_JEWEL,
    SP_STAR,
    SP_STAR0,
    SP_MINISTAR,
    SP_MINISTAR0,
    SP_LOCK,
    SP_HEART,
    SP_HEART0,
    SP_SKULL,
    SP_ARROW_L,
    SP_ARROW_R,
    SP_SNOW,
    SP_CAGE,
    SP_BIGBOULDER,
    SP_YZMA_LA,
    SP_YZMA_LB,
    SP_YZMA_SA,
    SP_YZMA_SB,
    SP_CHICHA_LA,
    SP_CHICHA_LB,
    SP_CHICHA_SA,
    SP_CHICHA_SB,
    SP_KRONK_LA,
    SP_KRONK_LB,
    SP_KRONK_SA,
    SP_KRONK_SB,
    SP_ZOEF_LA,
    SP_ZOEF_LB,
    SP_ZOEF_SA,
    SP_ZOEF_SB,
    SP_PEPPER_LA,
    SP_PEPPER_LB,
    SP_PEPPER_SA,
    SP_PEPPER_SB,
    SP_YZMA_BIG,
    SP_CHICHA_BIG,
    SP_KRONK_BIG,
    SP_ZOEF_BIG,
    SP_PEPPER_BIG,
    SP_BOSS_MOLE,
    SP_BOSS_SERPENT,
    SP_BOSS_TANUKI,
    SP_BOSS_SPHINX,
    SP_BOSS_TROLL,
    SP_BOSS_TIGER,
    SP_COUNT
};
#define SP_SMALL (SP_S_BOULDER - SP_L_BOULDER) /* add to a board picture for its 6x6 version */
#define SP_PIG SP_YZMA_LA /* + pig * 4: big step a, big step b, small step a, small step b */
#define SP_PIGBIG SP_YZMA_BIG /* + pig */
#define SP_BOSS SP_BOSS_MOLE /* + world */
static const Spr sprs[SP_COUNT] = {
    {0, 8, 8}, {64, 8, 8}, {128, 8, 8}, {192, 8, 8}, {256, 8, 8}, {320, 8, 8},
    {384, 8, 8}, {448, 8, 8}, {512, 8, 8}, {576, 8, 8}, {640, 8, 8}, {704, 8, 8},
    {768, 8, 8}, {832, 8, 8}, {896, 8, 8}, {960, 8, 8}, {1024, 8, 8}, {1088, 8, 8},
    {1152, 8, 8}, {1216, 6, 6}, {1252, 6, 6}, {1288, 6, 6}, {1324, 6, 6}, {1360, 6, 6},
    {1396, 6, 6}, {1432, 6, 6}, {1468, 6, 6}, {1504, 6, 6}, {1540, 6, 6}, {1576, 6, 6},
    {1612, 6, 6}, {1648, 6, 6}, {1684, 6, 6}, {1720, 6, 6}, {1756, 6, 6}, {1792, 6, 6},
    {1828, 6, 6}, {1864, 6, 6}, {1900, 7, 7}, {1949, 7, 7}, {1998, 5, 5}, {2023, 5, 5},
    {2048, 5, 7}, {2083, 5, 5}, {2108, 5, 5}, {2133, 7, 7}, {2182, 3, 5}, {2197, 3, 5},
    {2212, 5, 5}, {2237, 34, 2}, {2305, 14, 14}, {2501, 8, 8}, {2565, 8, 8}, {2629, 6, 6},
    {2665, 6, 6}, {2701, 8, 8}, {2765, 8, 8}, {2829, 6, 6}, {2865, 6, 6}, {2901, 8, 8},
    {2965, 8, 8}, {3029, 6, 6}, {3065, 6, 6}, {3101, 8, 8}, {3165, 8, 8}, {3229, 6, 6},
    {3265, 6, 6}, {3301, 8, 8}, {3365, 8, 8}, {3429, 6, 6}, {3465, 6, 6}, {3501, 30, 16},
    {3981, 30, 16}, {4461, 30, 16}, {4941, 30, 16}, {5421, 30, 16}, {5901, 28, 22}, {6517, 28, 22},
    {7133, 28, 22}, {7749, 28, 22}, {8365, 28, 22}, {8981, 28, 22},
};
/* '.' nothing, 'X' dark, 'o' lit */
static const char spr_px[] =
    "..XXXX...XX.XXX.XX.XXXXXX.XXXXXXXXXXXXXXXXXXXXXX.XXXXXX...XXXX....XXXX...XXXXXX.XXX..XXXXX.XX.XX"
    "XX.XX.XXXXX..XXX.XXXXXX...XXXX...........XX..XX..X....X..................X....X..XX..XX........."
    ".....X.X......X....XXX.X..XXXXX..XXXXX...XXXX...XXXX....XX........XXXX...X.XX.X.X.X..X.XXX.XX.XX"
    "X.X..X.XX..XX..X.X....X...XXXX......X......XX....XXXXXX.XX.XX.XXXX.XX.XXXX.XX.XXXXXXXXXX.XX..XX."
    "....X.......X......XXX.....X.X....X...X...X.X.X...XX..X....XXX............XXXX...X.XX.X.XXXXXXXX"
    ".X.XX.X...X..X.....XX...........X......XX......XX......XXX....XX.XXXXXX....XX......XX....XXXXXX."
    "..XXXX...XX.XXX.XX.XXXXXXXXXXXXXXXXXXXXX.XXXXXX....XX....XXXXXX..........XXXXXX..X....X..X.XX.X."
    ".X.XX.X..X....X..XXXXXX...........XX.X...X....X.X..............XX..............X.X....X...X.XX.."
    ".............XX..XXXXXX.XooXoXXXXoooXXoXXooXoXXX.XXXXXX..X.X.X...............XX..XXXXXX.XooXoXXX"
    "XoooXXoXXooXoXXX.XXXXXX...X.X.X..........XX..XX.XoXXXXoXXXXXXXXX.XXXXXX.XX.XX.XXX.X..X.X........"
    "X......XXX....XX.X.XX.X..XXXXXX.XXoXXoXX.XXXXXX.X.X..X.X..........X..X.....XX....XXXXXX.X.XXXX.X"
    ".XXooXX.XXXooXXX.XXXXXX.X.X..X.X.X....X...XXXX..XXXooXXX.XoXXoX.XXXooXXX.XoXXoX...XXXX...X....X."
    "...XX...X.XXXX.X.XXooXX.XXoXXoXX.XXooXX.X.XXXX.X...XX............XXXX.XX.XXXX.XXXXXXXXXXXXXXXX.X"
    "XXX..XXXX.XXXXXXXX..XXXX..XXXXXXXX.XXXX.XX..XXX....X............X....XXX..XX....X....X.X..XXX..X"
    "XX..XXX...X......XXXX.X.XX.XXX..XXX.XX.XX....X.XXXX...XX...XXXX.X.XX.XX.XX.XXXXXXX.X..X...X....."
    "X....XXX..X...X.X.X.X..XXX.........XXXX.X.XX.X.XXXX...XX........X....XX....XXX..XX.XXXX...XX...X"
    "XXX..XXXX.XX.XXXXXXXXX.XXXX...XX...XXXX........XXXX..X..X..X..X..XXXX.........XX...X..X.X......."
    "...X.X..X...XX......X..XXXX.XoXXXXXooXoX.XXXX..X.X......X..XXXX.XoXXXXXooXoX.XXXX...X.X..X..X.XX"
    "XXXXXoXXoX.XXXX.XX..XX......X....XX.XX.X.XXXX.XoXXoX.XXXX.X.XX.X.X..X...XX..XXXXXX.XooX.XXXXXX.X"
    "..X.X.XX.X.XXXX.XXooXXXXooXX.XXXX.X.XX.X..XX..XXXXXX.XooX..XooX.XXXXXX..XX.....X......X...XXXXXX"
    "X.XXXXX...XXX...XX.XX..X...X....X......X...XXX.XXX.X...X...X.X...X.X.X..X...X...X..XXXXX.XXX..X."
    "X........X..XX.XX.X.X..X.X.......XXX.X...XX...XXXXXXXX.XXXX.XXXXXXX.X.X.XXXXXXXXXX.XXX...X...X.X"
    ".X.X.XX...X.X.X...X....XXX...XXXXX..X.X.X..XXXXX...X.X...X.X.X..........X.XXXXX.XX..XX..XX.XXXXX"
    ".X..X.X.X.XXX.XX.XX.XXX.X.X.XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXoXoooXoooXoooXoooXoooXoooXoooXoo"
    "X....XXXXXX......XXXX..XXXX...XXX.XXXXXXXX..XX.XXXXXXXXX.XX.XXXXXXXXXXXXX.XXXXXXXXXXXX.XXXXXXXXX"
    "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX.X.XXXXXXXXXX.X..XXXXXXXXXXXX...XXXXXXXXXX......XXXXX"
    "X.................XX..XXXXXX.XooXoXXXXoooXXoXXooXoXXX.XXXXXX..X.X.X...............XX..XXXXXX.Xoo"
    "XoXXXXoooXXoXXooXoXXX.XXXXXX...X.X.X.....X..XXXX.XoXXXXXooXoX.XXXX..X.X......X..XXXX.XoXXXXXooXo"
    "X.XXXX...X.X..............XX..XXXXXX.XooooooXXoooooXXXooooooX.XXXXXX..X.X.X...............XX..XX"
    "XXXX.XooooooXXoooooXXXooooooX.XXXXXX...X.X.X.....X..XXXX.XooooXXoooXX.XXXX..X.X......X..XXXX.Xoo"
    "ooXXoooXX.XXXX...X.X..............XX..XXXXXX.XXoooXoXXoXoooXXXXoooXoX.XXXXXX..X.X.X............."
    "..XX..XXXXXX.XXoooXoXXoXoooXXXXoooXoX.XXXXXX...X.X.X.....X..XXXX.XoooXXXXoXXX.XXXX..X.X......X.."
    "XXXX.XoooXXXXoXXX.XXXX...X.X..............XX..XXXXXX.XooooooXXoooooXXXooooooX.XXXXXX.X.X.X.X...."
    "..........XX..XXXXXX.XooooooXXoooooXXXooooooX.XXXXXX..X.X.X.X....X..XXXX.XooooXXoooXX.XXXX.X.X.X"
    ".....X..XXXX.XooooXXoooXX.XXXX..X.X.X.............XX..XXXXXX.XooXXXXXXooXXXoXXooXXXXX.XXXXXX..X."
    "X.X...............XX..XXXXXX.XooXXXXXXooXXXoXXooXXXXX.XXXXXX...X.X.X.....X..XXXX.XoXXXXXoXXoX.XX"
    "XX..X.X......X..XXXX.XoXXXXXoXXoX.XXXX...X.X....................XX.XX...........XXXXXXXXXXXXXX.."
    "XXXX........XXoooooooXoXoXoXXXXXXX.......XooooooooXoXoXoXXXXXXXXXo....XooooooooooXoXoXoXXXXXXXXo"
    "X...XoooooooooXoXoXoXXXXXXXXXooX.XoooooooooooXoXoXoXXXXXXooooX.XooooooooooXoXoXoXXXXXXXooXooXXoo"
    "oooooooooXoXoXoXXXXXXXXXXXXXooooooooooXoXoXoXXXXXXXXXXXXXXoooooooooooXoXoXoXXXXXXXXXXX..Xooooooo"
    "ooXoXoXoXXXXXXXXXX....XooooooooooXoXoXoXXXXXXX.......XXoooooooXoXoXoXXXXXX...........XXXXXXXXXXX"
    "XXXXXX.............XX..XX......XX..XX..............................XX...........XXXXXXXXXXXXXX.."
    "XXXX........XXooooooooooooooXXXXXX.......XoooooooooooooooooooooXXX....Xooooooooooooooooooooooooo"
    "X...XooooooooooooooooooooooooooX.XoooooooooooooooooooooooXXooX.XoooooooooooooooooooooooXXoooXXoo"
    "ooooooooooooooooooooooooXXXXoooooooooooooooooooooooooXXXXXoooooooooooooooooooooooooXXX..Xooooooo"
    "ooooooooooooooooXX....XoooooooooooooooooooooXX.......XXooooooooooooooooXXX...........XXXXXXXXXXX"
    "XXXXXX.............XX..XX......XX..XX..............................XX...........XXXXXXXXXXXXXX.."
    "XoXX........XXoXoXoXoooooooXXXXXoX.......XXoXoXoXoooooooooXoXoXXXX....XXoXoXoXoXoooooooXoooooXoX"
    "X...XoXoXoXoXoooooooooXoooXoXoXX.XoXoXoXoXoXoooooooXoXoXoXXXoX.XXoXoXoXoXoooooooooXoXoXXXoXoXXoX"
    "oXoXoXoXoooooooXoXoXoXoXoXXXXoXoXoXoXoooooooooXoXoXoXoXoXXoXoXoXoXoXoooooooXoXoXoXoXXX..XoXoXoXo"
    "XoooooooooXoXoXoXX....XXoXoXoXoXoooooooXoXoXXX.......XXoXoXoXoooooooooXXXX...........XXXXXXXXXXX"
    "XXXXXX.............XX..XX......XX..XX..............................XX...........XXXXXXXXXXXXXX.."
    "XXXX........XXooooooooooooooXXXooX.......XoooooooooooooooXoXoooXXX....XooooXooooooooooooXoXooooo"
    "X...XoooooooooXooooooooXoXoooooX.XoooooXoooooooooXoooooooXXooX.XooooooooooXooooooooooooXXoooXXoo"
    "oooXoooooooooXooooooooooXXXXooooooooooXoooooooooooooooXXXXoooooXoooooooooXooooooooooXX..Xooooooo"
    "ooXoooooooooooooXX....XooooooooooooooXooooooXX.......XXooooooooooooooooXXX.........XXXXXXXXXXXXX"
    "XXXXXX............XXXXXXXX.X.X.XX..XX...........................X..XX...........XXXXXXXXXXXXXX.X"
    "XXXX........XXooooooXXXXXXXXXXXXXX.......XooooooooXXXXXXXXXoXXXXXX....XoooooooooXXoXXXXXXXoXXXXX"
    "X...XoooooooooXXXoXXXXXXXoXXXXXX.XooooooooooXXXXoXXXXXXXXooXXX.XooooooooooXoXXXoXXXXXXXooXXXXXoo"
    "ooooooooXXoXXXXXXXXXXXXXXXXXooooooooooXXXoXXXXXXXXXXXXXXXXooooooooooXXXXoXXXXXXXXXXXXX..Xooooooo"
    "ooXoXXXXXXXXXXXXXX....XoooooooooXXoXXXXXXXXXXX.......XXoooooooXXXXXXXXXXXX...........XXXXXXXXXXX"
    "XXXXXX.............XX..XX......XX..XX..............................................XXXXXXXX....."
    "............XXXXXXXXXXXXXX............XXXXXXXXXXXXXXXXXX.........XXXXXXXXXXXXXXXXXXXX.......XXXX"
    "XXXXXXXXXXXXXXXXXX......XXXXXooXXXXXXXXooXXXXX.....XXXXXXooXXXXXXXXooXXXXXX....XXXXXXXXXXXXXXXXX"
    "XXXXXXX....XXXXXXXXXooooooXXXXXXXXX....XXXXXXXXooooooooXXXXXXXX...XXXXXXXXXooXXXXooXXXXXXXXX..XX"
    "XXXXXXXoooXXoooXXXXXXXXX.XXXXXXXXXXXooooooXXXXXXXXXXXXoXXXXXXXXXXXXXXXXXXXXXXXXoXXoXoXXXXXXXXXoo"
    "XXXXXXXXXoXoXXoXoXoXXXXXXXooXXXXXXXoXoXoX..XoXoXXXXXXXXXXXXXXXXoXoX......XoXXXXXXXXXXXXXXXXoX..."
    ".......XXXXXXXXXXXXXXXX...................................................................X...X."
    "..XX...X...X.........XX..XX..XXXX..XX..XX....X...XX..XX..XXXX..XX..XX...XXX..XXX.XXX.XXXX.XXX.XX"
    "X..XXXXX.XXXXXXXXXXXXXXXXXXXX.XXX.XXXXXXXXXXXXXXXXXXXXXXXXXX..XXXXXXXXXXXXXXXXXXXXXXXXXX...XXXXo"
    "oooXXXXXXXXooooXXXX....XXXooXXooXXXXXXooXXooXXX....XXXXooooXXXXXXXXooooXXXX.....XXXXXXXXXXXXXXXX"
    "XXXXXX......XXXXXXXXXXXXXXXXXXXXXX.......XXXXXXXooXXooXXXXXXX........XXXXXXXXXXXXXXXXXXXX......."
    "..XXXXXXXXXXXXXXXXXX..........XoXoXoXoXXoXoXoXoX...........XXXXXXXXXXXXXXXX.............XXXXXXXX"
    "XXXXXX................XXXXooXXXX...................XXXooXXX.....................XXooXX.........."
    "...........XX....XX........................................XXX..................XXX...XXXXX....X"
    "XXXXXXX....XXXXX..XXoXXX.XXXXXXXXXXXX.XXXoXX..XXooXXXXXXXXXXXXXXXXXXooXX...XXXXXXXXXXXXXXXXXXXXX"
    "XXX....XXXXXXXXXXXXXXXXXXXXXXXX...XXXXoooooXXXXXXXXoooooXXXX..XXXoooXXooXXXXXXooXXoooXXX.XXXXooX"
    "XXXoXXXXXXoXXXXooXXXXXXXXXooXXooXXXXXXooXXooXXXXXXXXXXXooooooooooooooooXXXXXX.XXXXXXXooooXXXXooo"
    "oXXXXXXX..XXXXXXXXoooXXXXoooXXXXXXXX...XXXXXXXXooooooooXXXXXXXX....XXXXXXXXXooooooXXXXXXXXX....."
    "XXXXXXXXXXooXXXXXXXXXX.......XXXXXXXXXXXXXXXXXXXX..........XXXXXXXXXXXXXXXX..............XXXXXXX"
    "XXXXX..........................................................................XXXXXXXX........."
    ".......XXXXXXXXXXXXXXXX..........XXXXXXXXXXXXXXXXXXXX.......XXXooooooooooooooooXXX.....XXXooXXXX"
    "XXXXXXXXXXooXXX....XXooXXXXXXXXXXXXXXXXooXX...XXXoXXXXXXXXXXXXXXXXXXoXXX..XXooXXooooXXXXXXooooXX"
    "ooXX..XXoXXXoXXoXXXXXXoXXoXXXoXX.XXXoXXXXXXXXXXXXXXXXXXXXoXXXXXooXXXXXXXXXooXXXXXXXXXooXXXXoXXXX"
    "XXXXXXooXXXXXXXXXXoXXXXoXXXXXXXXXooooXXXXXXXXXoXXXXoXoXXXXXXXXXXXXXXXXXXoXoXXXXoXooXXXXooooooooX"
    "XXXooXoXXXooXXooXXXXXXXXXXXXXXooXXooXXoXXXXooXXXXXXXXXXXXooXXXXoXXoXXoXXoooXXXXXXXXoooXXoXXoXXoX"
    "XooXXXooooooooooXXXooXXoXXXXXXooXXXXXXXXXXXXXXooXXXXX..........................................."
    ".............X..........................XXX........................XXXXX......XXXXXXXXXX......XX"
    "X.XXX...XXXXXXXXXXXXXX...XXX..XXXX.XXXXXXXXXXXXXXXX.XXXX...XXXXXXXXXXXXXXXXXXXXXXXX....XXXXXXXXX"
    "XXXXXXXXXXXXXXX....XXXoooooXXXXXXXXoooooXXX...XXXXXXooXXXXXXXXXXooXXXXXX..XXXXXXooXXXXooXXXXooXX"
    "XXXX..XXXXXXXXXXXooooXXXXXXXXXXX.XXXXXXXXXXXXooooXXXXXXXXXXXXXXXXXXXXXXXooooooXXXXXXXXXXXXXXXXXX"
    "XXXXooooooXXXXXXXXXXX.XXXXXXXXXXXXXXXXXXXXXXXXXX..XXXoXXXXXXXXXXXXXXXXXXoXXX...XXooXoooooooooooo"
    "ooXooXX....XXooXXXXXXXXXXXXXXXXooXX.....XXoXXXXXXXXXXXXXXXXoXX.......XXXXXXXXXXXXXXXXXXXX......."
    "...XXXXXXXXXXXXXXXX.............................................XXXXXX....................XXXooo"
    "oXXX...........XX....XXXXooooXXXX....XX...XXXX.XXXXXXXXXXXXXXXX.XXXX..XXoXXXXXXXXXXXXXXXXXXXXoXX"
    "..XXoXXXXXoXXXXXXXXoXXXXXoXX...XXXXXXooXXoXXoXXooXXXXXX....XXXooooXXXoXXoXXXooooXXX...XXXXoXXoXX"
    "XXXXXXXXoXXoXXXX..XooXooooXXXXooXXXXooooXooX.XXXXXXXXXXXXooooXXXXXXXXXXXXXoooXXXXXXXooooooXXXXXX"
    "XoooXXXXXXXXXXXXoXXXXoXXXXXXXXXXX.XoooXXXXXXooXXooXXXXXXoooX..XXXXXXXXooXooooXooXXXXXXXX...XooXX"
    "XXXooooooooXXXXXooX....XXXXXXXXXXXXXXXXXXXXXXXX.....XXXXXXoXoXooXoXoXXXXXX.......XXXXXXXXXXXXXXX"
    "XXXXX..........XXXXXXXXXXXXXXXX..............................................................";

/* 3x5 font, space to Z, then '[' = the E with two dots: bit k is pixel k, counted row by row */
static const uint16_t font[60] = {
    0x0000, 0x2092, 0x0000, 0x0000, 0x0000, 0x52a5, 0x6aaa, 0x0012, 0x4494, 0x1491,
    0x0aa8, 0x05d0, 0x1400, 0x01c0, 0x2000, 0x12a4, 0x7b6f, 0x749a, 0x72a3, 0x38a3,
    0x49ed, 0x38cf, 0x7bce, 0x24a7, 0x7bef, 0x39ef, 0x0410, 0x0000, 0x4454, 0x0e38,
    0x1511, 0x20a3, 0x0000, 0x5bea, 0x3aeb, 0x624e, 0x3b6b, 0x72cf, 0x12cf, 0x6b4e,
    0x5bed, 0x7497, 0x2b24, 0x5aed, 0x7249, 0x5bfd, 0x5b6b, 0x2b6a, 0x12eb, 0x6b6a,
    0x5aeb, 0x388e, 0x2497, 0x7b6d, 0x2b6d, 0x5fed, 0x5aad, 0x24ad, 0x72a7, 0x72fd,
};

/* a level: size, par (moves; 0 for a boss), seconds for three stars, its critters, its boss (255 = none), its map */
typedef struct {
    uint8_t w, h, par, par_time, npat, pat, boss;
    uint16_t map;
} LevelDef;
static const LevelDef level_defs[LEVEL_COUNT] = {
    {9, 9, 15, 20, 0, 0, 255, 0}, {9, 9, 16, 20, 0, 0, 255, 81}, {9, 9, 22, 20, 0, 0, 255, 162}, {9, 9, 31, 25, 0, 0, 255, 243},
    {9, 9, 29, 25, 0, 0, 255, 324}, {9, 9, 25, 25, 0, 0, 255, 405}, {9, 9, 27, 25, 0, 0, 255, 486}, {9, 9, 26, 30, 0, 0, 255, 567},
    {9, 9, 30, 30, 0, 0, 255, 648}, {9, 9, 26, 25, 0, 0, 255, 729}, {9, 9, 39, 35, 0, 0, 255, 810}, {11, 9, 0, 0, 1, 0, 0, 891},
    {12, 8, 29, 30, 0, 1, 255, 990}, {12, 8, 24, 30, 0, 1, 255, 1086}, {12, 8, 34, 35, 0, 1, 255, 1182}, {11, 11, 34, 35, 1, 1, 255, 1278},
    {9, 9, 43, 40, 1, 2, 255, 1399}, {11, 9, 38, 40, 1, 3, 255, 1480}, {11, 11, 41, 40, 1, 4, 255, 1579}, {11, 9, 38, 50, 1, 5, 255, 1700},
    {11, 9, 35, 45, 1, 6, 255, 1799}, {13, 9, 48, 55, 1, 7, 255, 1898}, {13, 11, 77, 65, 1, 8, 255, 2015}, {13, 10, 0, 0, 1, 9, 1, 2158},
    {8, 9, 31, 45, 1, 10, 255, 2288}, {8, 8, 25, 35, 0, 11, 255, 2360}, {8, 9, 56, 60, 1, 11, 255, 2424}, {11, 9, 100, 65, 1, 12, 255, 2496},
    {12, 9, 66, 55, 1, 13, 255, 2595}, {12, 9, 71, 60, 2, 14, 255, 2703}, {12, 8, 50, 50, 2, 16, 255, 2811}, {10, 8, 46, 45, 1, 18, 255, 2907},
    {9, 8, 94, 75, 2, 19, 255, 2987}, {10, 10, 87, 70, 2, 21, 255, 3059}, {12, 9, 78, 70, 2, 23, 255, 3159}, {13, 9, 0, 0, 2, 25, 2, 3267},
    {10, 9, 74, 65, 1, 27, 255, 3384}, {11, 10, 73, 60, 1, 28, 255, 3474}, {11, 9, 64, 55, 1, 29, 255, 3584}, {13, 11, 57, 75, 2, 30, 255, 3683},
    {13, 11, 77, 75, 2, 32, 255, 3826}, {11, 9, 37, 45, 1, 34, 255, 3969}, {12, 10, 128, 85, 2, 35, 255, 4068}, {13, 9, 118, 80, 1, 37, 255, 4188},
    {12, 9, 104, 95, 2, 38, 255, 4305}, {12, 10, 129, 90, 2, 40, 255, 4413}, {13, 9, 129, 120, 2, 42, 255, 4533}, {13, 9, 0, 0, 2, 44, 3, 4650},
    {11, 8, 96, 75, 2, 46, 255, 4767}, {11, 10, 93, 85, 2, 48, 255, 4855}, {10, 8, 99, 80, 1, 50, 255, 4965}, {10, 8, 79, 70, 2, 51, 255, 5045},
    {11, 9, 108, 80, 1, 53, 255, 5125}, {10, 10, 93, 85, 3, 54, 255, 5224}, {12, 9, 125, 90, 1, 57, 255, 5324}, {10, 10, 122, 90, 1, 58, 255, 5432},
    {11, 11, 115, 85, 1, 59, 255, 5532}, {12, 11, 110, 80, 1, 60, 255, 5653}, {11, 11, 151, 95, 1, 61, 255, 5785}, {13, 10, 0, 0, 3, 62, 4, 5906},
    {13, 9, 114, 90, 2, 65, 255, 6036}, {10, 9, 86, 80, 2, 67, 255, 6153}, {12, 8, 134, 100, 2, 69, 255, 6243}, {11, 9, 94, 70, 2, 71, 255, 6339},
    {13, 9, 151, 105, 1, 73, 255, 6438}, {13, 9, 208, 135, 3, 74, 255, 6555}, {11, 11, 129, 100, 3, 77, 255, 6672}, {12, 9, 153, 115, 0, 80, 255, 6793},
    {13, 11, 132, 100, 3, 80, 255, 6901}, {10, 9, 117, 100, 1, 83, 255, 7044}, {11, 10, 106, 85, 3, 84, 255, 7134}, {13, 11, 0, 0, 3, 87, 5, 7244},
};
/* '#' wall, ' ' outside, '.' floor, P guinea pig, B boulder, G goal, c carrot, v lettuce, r pepper, w water,
   R treasure, K catapult, T the button */
static const char level_maps[] =
    "##########v......##.......##c#G#...##.B.....##....#..##....P..##.......####################...G."
    ".v##...#...##....B#.##..#....##..P....##.......##......c####################R..v...##...#...##.."
    "...#.##.....P.##.....B.##....#..##c.r.G..####################..P....##.......##G.....w###B#..#.#"
    "#.......##.#B....##.v.G..c####################r.#...c##.......##..##...##..P....##..G....##.B#.."
    "B.##..v...G####################......R##....#..##.#B....##P......##...G.#.##..##B..##..vG..c####"
    "################..G..c.##r..B.#.###..B...##.G##...##v#..P..##.......##.......###################"
    "#c.....v##.rB....##G#.....##..#....###......##..#B.#.##...P..G####################v..P...##....."
    "..##..#...###..#..Bw##......G##.#.#B#.##G....cR####################.......##....#..##.r#.P.###c#"
    "....G##.....#.##.#B.B..##vG....w####################rGc....##...#G#.##.#...B.##.....#.###..#.B.#"
    "#......P##v......######################...K.K..R##.........##.#...#...##.........##.........##.."
    "..T....###.......## ######### ######      #....###    #..#...###  #P.....Bc######.......G#  ###v"
    "...B.#    ###r..G#      ############      #....###    #.....P###  #.....B..######G..#G..v#  ###c"
    "B....#    ###...r#      ############      #GP..###    #......###  #...B#...######..B....v#  ###c"
    ".....#    ###G.wR#      ######   #####      #G.c#      #.#B#   ####.B.#####......#..##.......P.#"
    "#G........#####...####   #...#      #v..#      #####     #####    #r..#  ###...####G......##.##."
    "...##cB...P.####B..###  #v.G#    #####     #####     ##...##   ##..B..## ##P.#...G###..G#..#.r##"
    "#c.B..BR## ##..#..##   ##.vG##     #####      #####      #r.c#      #.#.#   ####...#####v....GPG"
    ".##.B..B#.#.##..G......#####B..####   #...#      #...#      #####      #####     ##.w.##   ##..#"
    "..## ##.B..#B.###G....GP..###c..##B.## ##v....##   ##G..##     #####      #####     ##w.R##   ##"
    ".B#.v## ##.....G.###..B#.#...###P...#G.## ##cB..###   ##..G##     #####   ##############..GP.#.."
    "...##..#..G.....##..#######B.##.B#     #..##..#######B.##r#.........##.v.....#G.c###############"
    "#############.P.........##.#G........##..#######.###..#     #..##.##     #B.##..#     #..##.B###"
    "####B###...........##v....G.G..c############################...K...K..R##...........##..#......#"
    ".##....#......###..........##...........##.....T.....###.........## ########### #########G.....#"
    "#...P.G##...B..##...B####.B.r#  #c#c##  #.vG#   #####   #########G....v##w.BBB.##...P.G##....###"
    "#c#r##  #G..#   #####   #########G...Rc##.B.BB.##......##.....c##...r.###G#G.## #v.P.#  ######  "
    "############c..v#..G.##..B.B..#r##....#...G##....#G#..##.........##..B.#....##...c#P...#########"
    "###     #############....r##...##...#G##....P.#...##..BB#.B...##G...#.....##........Gc##v...####"
    "#########      #######     #..G.G##    #..##P.######......B...##rB........##...G#.....######..#."
    "BR#    #v....c#    ##############      #v...########G.#.G..P.G##..#.##....##..B.##B...##..r###.B"
    "..########c..c#      ###########     #P.#####  #G....G####...#...G####BBr...##.B.c...v##r..#####"
    "######     ######   ##..w#####.B....v##P.#B#..##G##.c..##.B...r.##G...R.G#####################G."
    "..G..c##......#.##.B#.....##...##..###.P.##.rG##..#.....##.B.B....##.......v####################"
    "####G.....r..G##..........##v#.....#..##.#.####...##..B.B.P...##.B........##c.....#G.r##########"
    "#################...K...K..R##...........##....#..##..##...........###.......#..# #....T....## #"
    ".........#  ########### ###########.....vGc##.B......##r......v####B...###  #.G#G#    #BP..#    "
    "#....#    ######  ############G.cG....r##..#..P.B.##v.G......#####..B####   #...#      #.vB#    "
    "  #...#      #c..#      #####   ############v......rG##.BB.B..#c##..P....GR####....####  #....# "
    "    #....#     #.G.r#     ######       #####       ##...##     ##G....##   ##..G#...## ##....#v."
    "B.###..#...##.BP###..#.....r## ##...c.Br##   ##.....##     ##G..##       #####        #####     "
    "  ##v.r##     ##...Bc##   ##.B#.#..## ##P.......G###..B.#.#...r###...G....G## ##..#.#..##   ##.."
    "...##     ##...##       #####       #####     ##Rc.##   ##vB...## ##rB.#...###P.B.#....###c..G.."
    "### ##..#.G##   ##..G##     #####   #####  ######c..#  #..r##..B#  #...##...####G..##.....#....#"
    "#.....GP.#.##...####.#.##.BB#  #.B.##G.r#  #v.G######  ##########   ######v.c#   #..G##.B.#####."
    ".w##rB.......B.##.v.#....B#.##...#####P#G##..G#   #...##G.c#   #...######   ##############   #v."
    ".G...#   #...#...#   ##..G...#   #####.######   #rB.PBR.#   #...B#B.#   #G.G.v.c#   ############"
    "##  ######v..#  #v.G##...#  #...##..#####.B.##...#.....###....Bc..B.##...####.#r##..w#  #PB.##G."
    "r#  #G.G######  ###############   #.c...#.r#   #.B##.Br.#   #..B....v#   #####..######   #G...G."
    ".G#   #...##.B.#   #G...P...#   ########################...K.K.K..R##...........##..#.......####"
    "..#....#..##...#.......##.....T.#..####.........#  ########### ##### ######P..# #G.c##.BB# #...#"
    "#...###G..##...G.....##..B#v.cB.##G..r.v..v################# ######GrG# #...##...# #...##...# #c"
    "..##.B.# ##.###v..###...##.v..v#.#G##.B.BB....##v.#.P...G#######################G.G##..G##...##."
    "B.##...##.BP##....c.B.##...r#rB.##G.R.v.c.######################PG.Gr.v.##..B..#..##..r..BBr##G."
    "..#...##......B######G..c#    ######  ######     #v..G#######B...B..r##........G##..#..BPB.##..."
    "...#####..G##.#   #r..vGc#   ########   ###########.r...c.G##c#...G#.##.#..B.BP##G#...#####..G.."
    "#   #....B#   #.Bc..#   #Rv...#   #######   #########   #G.G#..c#   #......G#   ##.rB...#   ####"
    "#..#####   #PB.rBv.#   #.#.#.B.#   #..G...r#   #########  ######    #....#  ###.#.G####...#...r#"
    "#P....G#G##.#B#..v.##.B.....c####BB..###  #v.rG#    ######  ########   #...#.G#   #......#   #.."
    ".#.c#   #.G...##   ####..#####   #G#v..r#   #...BB.#   #.B.BP.#   #Rv..cG#   #################  "
    " #c..c..G#   #.rB..B.#   #r...##G#   #Gv.....#   #####..#####   #G..P...#   #..#....#   #.#..BB."
    "#   #r.....w#   #########   #####      #G.G#      #...#   ####r.######.c....#.r##..B#.....##.B.."
    "B...v#####v#G####   #.B.#      #G.P#      #####   ##############...K.K.K..R##...........##...###"
    ".....##.......##..##..........###......#..## ##....T....#  #.........#  ########### ############"
    "##v.......c.G##.......#G.w##..#....G#..##...P....G..##..#.#B.##v.##.B.B.....B.##v.......r.c#####"
    "####################.G.G....##G#..#...##........##...##rBv##P..#.Bv.##.#..vBB.##.G...c.c########"
    "###      #############r..v##...c##G..G##.B.RcB....##.r..##...G##vB#B......##G..P#############   "
    "   ############G...G...v##....#.PB.##..#...#B.##...G#....##..#..B#..##.B.#..c..##v..r.r.vG######"
    "############       #G..G#########.BBP..B.B.r##....##.....##.....r..#G###....##....G##.v.v##....."
    "########r...c#      ##############      #..P.v########...B.B.BrBR##...#G#.v.vG##.....#...#.##..."
    ".....#..##G...G#.....########c...c#      ###################..#G..#..##......G.w##..#...#G###..."
    ".....G###.B......##rBB......##.c#v..#..##cBP.#....##.r.v.....#################  ######Gw.#  #..r"
    "##...####BB.##.#G.G#...v##.....B..c.##..#...#c..##...####.Bv##G.P#  #c..######  ##########   ###"
    "###G..#   #rRv##.cB#   #...##G#.#####...##....B..#...##.P#........##...B.......##.B.#####.#.##.."
    ".#   #c.v##...#   #G.G######   ################.....#Gc##.B.BP...##.......G##.B.##...##..#.G#v.#"
    "#.B#r.r.v##.......G################ ######.v.# #G.r##rB.###...##.B.#.P...##vB.#.....##...B.....#"
    "#G#G###...##...# #...##c.v# #.G####### ###################...K.K.K..R##...........##..#....#...#"
    "##.#........###...#.#...###...##......##..#........###....T..#.## #.........#  ########### ";

/* a critter: number of cells of its route, round and round (1) or back and forth (0), frames per cell, the cells */
typedef struct {
    uint8_t n, loop, period;
    uint8_t xy[10];
} PatrolDef;
static const PatrolDef patrol_defs[90] = {
    {5, 0, 69, {1, 2, 1, 3, 1, 4, 1, 5, 1, 6}},
    {5, 0, 66, {4, 4, 4, 5, 4, 6, 4, 7, 4, 8}},
    {4, 1, 66, {4, 2, 5, 2, 5, 3, 4, 3, 0, 0}},
    {5, 0, 66, {6, 2, 6, 3, 6, 4, 6, 5, 6, 6}},
    {5, 0, 66, {4, 2, 4, 3, 4, 4, 4, 5, 4, 6}},
    {5, 0, 66, {4, 2, 4, 3, 4, 4, 4, 5, 4, 6}},
    {5, 0, 66, {5, 3, 5, 4, 5, 5, 5, 6, 5, 7}},
    {5, 0, 66, {6, 6, 7, 6, 8, 6, 9, 6, 10, 6}},
    {5, 0, 66, {4, 8, 5, 8, 6, 8, 7, 8, 8, 8}},
    {5, 0, 66, {11, 3, 11, 4, 11, 5, 11, 6, 11, 7}},
    {3, 0, 61, {1, 4, 2, 4, 3, 4, 0, 0, 0, 0}},
    {5, 0, 61, {2, 3, 3, 3, 4, 3, 5, 3, 6, 3}},
    {5, 0, 61, {2, 3, 2, 4, 2, 5, 2, 6, 2, 7}},
    {5, 0, 61, {2, 3, 2, 4, 2, 5, 2, 6, 2, 7}},
    {5, 0, 61, {6, 5, 7, 5, 8, 5, 9, 5, 10, 5}},
    {4, 0, 61, {6, 7, 7, 7, 8, 7, 9, 7, 0, 0}},
    {5, 0, 61, {2, 1, 2, 2, 2, 3, 2, 4, 2, 5}},
    {4, 1, 61, {9, 4, 10, 4, 10, 5, 9, 5, 0, 0}},
    {4, 1, 61, {6, 4, 7, 4, 7, 5, 6, 5, 0, 0}},
    {4, 0, 61, {3, 2, 4, 2, 5, 2, 6, 2, 0, 0}},
    {3, 0, 61, {7, 3, 7, 4, 7, 5, 0, 0, 0, 0}},
    {5, 0, 61, {6, 2, 6, 3, 6, 4, 6, 5, 6, 6}},
    {5, 0, 61, {3, 8, 4, 8, 5, 8, 6, 8, 7, 8}},
    {5, 0, 61, {2, 7, 3, 7, 4, 7, 5, 7, 6, 7}},
    {5, 0, 61, {2, 2, 3, 2, 4, 2, 5, 2, 6, 2}},
    {4, 0, 61, {11, 2, 11, 3, 11, 4, 11, 5, 0, 0}},
    {4, 0, 61, {1, 1, 1, 2, 1, 3, 1, 4, 0, 0}},
    {5, 0, 57, {3, 3, 4, 3, 5, 3, 6, 3, 7, 3}},
    {3, 0, 57, {2, 1, 2, 2, 2, 3, 0, 0, 0, 0}},
    {4, 1, 57, {5, 4, 6, 4, 6, 5, 5, 5, 0, 0}},
    {5, 0, 57, {5, 4, 5, 5, 5, 6, 5, 7, 5, 8}},
    {4, 1, 57, {7, 2, 8, 2, 8, 3, 7, 3, 0, 0}},
    {5, 0, 57, {6, 2, 6, 3, 6, 4, 6, 5, 6, 6}},
    {5, 0, 57, {8, 3, 8, 4, 8, 5, 8, 6, 8, 7}},
    {5, 0, 57, {6, 2, 6, 3, 6, 4, 6, 5, 6, 6}},
    {5, 0, 57, {2, 2, 2, 3, 2, 4, 2, 5, 2, 6}},
    {4, 1, 57, {9, 2, 10, 2, 10, 3, 9, 3, 0, 0}},
    {5, 0, 57, {3, 3, 4, 3, 5, 3, 6, 3, 7, 3}},
    {4, 1, 57, {5, 2, 6, 2, 6, 3, 5, 3, 0, 0}},
    {3, 0, 57, {1, 2, 2, 2, 3, 2, 0, 0, 0, 0}},
    {5, 0, 57, {2, 3, 2, 4, 2, 5, 2, 6, 2, 7}},
    {5, 0, 57, {5, 4, 6, 4, 7, 4, 8, 4, 9, 4}},
    {4, 0, 57, {4, 3, 5, 3, 6, 3, 7, 3, 0, 0}},
    {4, 1, 57, {5, 5, 6, 5, 6, 6, 5, 6, 0, 0}},
    {5, 0, 57, {2, 3, 2, 4, 2, 5, 2, 6, 2, 7}},
    {3, 0, 57, {9, 5, 9, 6, 9, 7, 0, 0, 0, 0}},
    {5, 0, 52, {5, 4, 6, 4, 7, 4, 8, 4, 9, 4}},
    {4, 1, 52, {1, 4, 2, 4, 2, 5, 1, 5, 0, 0}},
    {5, 0, 52, {3, 2, 3, 3, 3, 4, 3, 5, 3, 6}},
    {5, 0, 52, {8, 1, 8, 2, 8, 3, 8, 4, 8, 5}},
    {5, 0, 52, {2, 1, 2, 2, 2, 3, 2, 4, 2, 5}},
    {5, 0, 52, {2, 5, 3, 5, 4, 5, 5, 5, 6, 5}},
    {4, 1, 52, {4, 2, 5, 2, 5, 3, 4, 3, 0, 0}},
    {5, 0, 52, {4, 1, 4, 2, 4, 3, 4, 4, 4, 5}},
    {5, 0, 52, {4, 4, 4, 5, 4, 6, 4, 7, 4, 8}},
    {4, 1, 52, {1, 5, 2, 5, 2, 6, 1, 6, 0, 0}},
    {4, 1, 52, {4, 1, 5, 1, 5, 2, 4, 2, 0, 0}},
    {5, 0, 52, {1, 2, 2, 2, 3, 2, 4, 2, 5, 2}},
    {5, 0, 52, {5, 1, 5, 2, 5, 3, 5, 4, 5, 5}},
    {5, 0, 52, {1, 2, 2, 2, 3, 2, 4, 2, 5, 2}},
    {5, 0, 52, {5, 9, 6, 9, 7, 9, 8, 9, 9, 9}},
    {5, 0, 52, {5, 5, 6, 5, 7, 5, 8, 5, 9, 5}},
    {5, 0, 60, {1, 2, 1, 3, 1, 4, 1, 5, 1, 6}},
    {4, 0, 60, {7, 5, 8, 5, 9, 5, 10, 5, 0, 0}},
    {3, 0, 60, {4, 2, 5, 2, 6, 2, 0, 0, 0, 0}},
    {5, 0, 48, {1, 2, 1, 3, 1, 4, 1, 5, 1, 6}},
    {5, 0, 48, {7, 3, 7, 4, 7, 5, 7, 6, 7, 7}},
    {5, 0, 48, {4, 3, 5, 3, 6, 3, 7, 3, 8, 3}},
    {4, 1, 48, {3, 6, 4, 6, 4, 7, 3, 7, 0, 0}},
    {5, 0, 48, {8, 1, 8, 2, 8, 3, 8, 4, 8, 5}},
    {3, 0, 48, {3, 2, 3, 3, 3, 4, 0, 0, 0, 0}},
    {5, 0, 48, {2, 1, 2, 2, 2, 3, 2, 4, 2, 5}},
    {4, 0, 48, {9, 3, 9, 4, 9, 5, 9, 6, 0, 0}},
    {5, 0, 48, {8, 2, 8, 3, 8, 4, 8, 5, 8, 6}},
    {5, 0, 48, {1, 4, 2, 4, 3, 4, 4, 4, 5, 4}},
    {5, 0, 48, {7, 6, 8, 6, 9, 6, 10, 6, 11, 6}},
    {3, 0, 48, {7, 4, 8, 4, 9, 4, 0, 0, 0, 0}},
    {5, 0, 48, {6, 2, 6, 3, 6, 4, 6, 5, 6, 6}},
    {5, 0, 48, {8, 4, 8, 5, 8, 6, 8, 7, 8, 8}},
    {5, 0, 48, {2, 1, 2, 2, 2, 3, 2, 4, 2, 5}},
    {5, 0, 48, {6, 5, 7, 5, 8, 5, 9, 5, 10, 5}},
    {4, 1, 48, {10, 2, 11, 2, 11, 3, 10, 3, 0, 0}},
    {3, 0, 48, {1, 8, 2, 8, 3, 8, 0, 0, 0, 0}},
    {5, 0, 48, {1, 2, 1, 3, 1, 4, 1, 5, 1, 6}},
    {5, 0, 48, {9, 2, 9, 3, 9, 4, 9, 5, 9, 6}},
    {3, 0, 48, {7, 5, 7, 6, 7, 7, 0, 0, 0, 0}},
    {3, 0, 48, {1, 7, 2, 7, 3, 7, 0, 0, 0, 0}},
    {5, 0, 48, {7, 4, 8, 4, 9, 4, 10, 4, 11, 4}},
    {4, 0, 48, {8, 7, 9, 7, 10, 7, 11, 7, 0, 0}},
    {3, 0, 48, {1, 1, 1, 2, 1, 3, 0, 0, 0, 0}},
};

/* a boss fight: catapults, who is in the cage (1 Zoef, 2 Pepper), the button, and per round where its
   8 drop sets start in boss_drops and the shortest solution of each */
typedef struct {
    uint8_t ncat, captive;
    uint8_t cat[6];
    uint8_t trig[2];
    uint16_t drops[3];
    uint8_t moves[3][DROP_SETS];
} BossDef;
static const BossDef boss_defs[WORLD_COUNT] = {
    {2, 0, {4, 1, 6, 1, 0, 0}, {5, 6}, {0, 32, 64}, {{21, 15, 21, 21, 19, 23, 23, 23}, {23, 25, 19, 21, 25, 25, 27, 21}, {23, 23, 27, 27, 29, 31, 31, 27}}},
    {2, 1, {4, 1, 8, 1, 0, 0}, {6, 7}, {96, 128, 160}, {{23, 19, 21, 21, 21, 23, 23, 23}, {27, 23, 23, 23, 27, 27, 23, 25}, {21, 21, 25, 27, 29, 29, 25, 29}}},
    {2, 0, {4, 1, 8, 1, 0, 0}, {6, 6}, {192, 224, 256}, {{22, 26, 14, 22, 16, 18, 24, 26}, {22, 24, 28, 28, 26, 26, 26, 28}, {34, 30, 32, 32, 26, 28, 30, 28}}},
    {3, 2, {4, 1, 6, 1, 8, 1}, {6, 6}, {288, 336, 384}, {{26, 34, 28, 28, 36, 32, 32, 34}, {36, 36, 38, 38, 34, 34, 36, 40}, {36, 40, 40, 42, 46, 46, 48, 48}}},
    {3, 0, {4, 1, 6, 1, 8, 1}, {6, 7}, {432, 480, 528}, {{37, 39, 41, 41, 43, 47, 43, 41}, {43, 45, 49, 43, 47, 49, 53, 49}, {57, 59, 55, 57, 53, 53, 61, 67}}},
    {3, 0, {4, 1, 6, 1, 8, 1}, {6, 8}, {576, 624, 672}, {{36, 32, 34, 36, 38, 36, 42, 44}, {42, 42, 44, 38, 44, 44, 46, 48}, {50, 56, 60, 44, 52, 56, 50, 54}}},
};
static const uint8_t boss_drops[720] = {
    3, 3, 8, 2, 4, 5, 5, 3, 3, 3, 7, 4, 3, 3, 7, 5, 7, 4, 8, 2, 2, 2, 4, 5, 3, 5, 8, 3, 2, 5, 5, 3,
    3, 4, 6, 4, 2, 4, 8, 3, 6, 5, 7, 4, 5, 4, 6, 5, 3, 4, 7, 6, 3, 5, 7, 5, 2, 2, 2, 4, 7, 6, 8, 2,
    6, 4, 8, 6, 6, 5, 8, 5, 8, 2, 8, 6, 2, 5, 6, 5, 2, 2, 2, 6, 3, 6, 8, 6, 2, 6, 3, 4, 7, 5, 8, 6,
    2, 2, 7, 3, 4, 5, 8, 5, 2, 2, 8, 6, 6, 2, 10, 4, 3, 5, 6, 3, 4, 7, 10, 2, 2, 3, 5, 3, 2, 3, 6, 4,
    3, 4, 9, 5, 6, 4, 10, 4, 7, 5, 10, 2, 6, 4, 9, 5, 5, 3, 9, 7, 5, 3, 10, 6, 6, 5, 9, 5, 2, 5, 8, 6,
    8, 6, 9, 3, 7, 4, 7, 6, 7, 3, 9, 7, 5, 6, 9, 6, 5, 5, 10, 7, 2, 3, 3, 5, 3, 7, 4, 4, 2, 4, 3, 5,
    6, 2, 10, 2, 3, 3, 10, 2, 4, 5, 6, 2, 5, 4, 10, 2, 5, 4, 6, 3, 3, 3, 6, 4, 2, 4, 7, 3, 2, 2, 10, 4,
    4, 6, 7, 5, 3, 6, 6, 3, 4, 5, 8, 5, 3, 3, 10, 6, 5, 5, 9, 4, 6, 3, 10, 6, 2, 4, 5, 4, 2, 6, 7, 4,
    2, 4, 8, 5, 2, 2, 2, 4, 3, 5, 8, 6, 3, 6, 9, 4, 2, 3, 3, 5, 2, 5, 5, 5, 2, 6, 5, 5, 9, 4, 10, 6,
    2, 2, 5, 3, 7, 3, 2, 2, 5, 3, 10, 4, 4, 6, 5, 3, 7, 3, 7, 3, 8, 4, 9, 3, 2, 2, 7, 5, 10, 4, 5, 3,
    7, 4, 10, 6, 5, 5, 8, 4, 10, 3, 5, 5, 10, 2, 10, 4, 3, 5, 7, 3, 8, 4, 2, 2, 3, 6, 7, 4, 3, 5, 5, 3,
    7, 3, 2, 2, 3, 5, 8, 4, 5, 5, 9, 3, 10, 5, 6, 4, 10, 2, 10, 5, 7, 3, 7, 5, 10, 6, 3, 5, 5, 4, 7, 4,
    8, 4, 9, 3, 10, 5, 5, 5, 8, 5, 10, 6, 3, 6, 7, 5, 10, 4, 4, 6, 10, 2, 10, 5, 3, 5, 6, 4, 10, 5, 3, 5,
    6, 4, 10, 6, 8, 4, 10, 3, 10, 6, 3, 5, 9, 3, 10, 6, 3, 3, 5, 4, 7, 3, 2, 4, 7, 3, 10, 4, 2, 6, 7, 4,
    10, 3, 2, 3, 4, 4, 10, 3, 2, 3, 7, 3, 8, 6, 3, 3, 7, 3, 8, 7, 2, 2, 3, 6, 10, 3, 2, 4, 3, 3, 6, 5,
    2, 6, 3, 4, 7, 3, 4, 7, 6, 5, 10, 4, 3, 7, 4, 4, 6, 4, 4, 4, 4, 7, 9, 3, 3, 3, 3, 6, 4, 4, 2, 3,
    2, 5, 5, 4, 2, 6, 8, 6, 10, 3, 3, 5, 3, 7, 10, 4, 3, 5, 5, 4, 8, 7, 2, 2, 3, 4, 9, 6, 2, 4, 5, 6,
    8, 6, 2, 5, 6, 5, 8, 7, 2, 2, 2, 7, 4, 6, 2, 5, 3, 7, 5, 5, 2, 7, 4, 5, 8, 6, 2, 7, 5, 4, 9, 7,
    2, 3, 7, 3, 10, 2, 2, 2, 5, 3, 6, 4, 4, 4, 5, 7, 7, 3, 2, 6, 6, 4, 7, 3, 4, 4, 5, 3, 10, 8, 6, 5,
    8, 6, 9, 3, 2, 3, 5, 3, 10, 8, 2, 4, 5, 4, 8, 6, 6, 4, 7, 7, 8, 5, 4, 4, 5, 7, 7, 6, 5, 4, 5, 7,
    8, 6, 5, 3, 7, 7, 8, 8, 5, 4, 8, 8, 10, 6, 6, 4, 8, 8, 10, 5, 6, 4, 8, 8, 9, 6, 5, 4, 8, 6, 8, 8,
    3, 5, 5, 7, 10, 6, 2, 3, 3, 8, 10, 6, 2, 5, 2, 8, 10, 3, 4, 8, 9, 6, 10, 2, 2, 6, 8, 5, 10, 8, 2, 4,
    3, 8, 8, 6, 2, 7, 3, 5, 6, 5, 2, 7, 8, 8, 10, 8,
};

/* the worlds */
static const char* const world_names[6] = {
    "BLOSSOM GARDEN",
    "JUNGLE TEMPLE",
    "ZEN GARDEN",
    "DESERT OASIS",
    "NORTHERN LIGHTS",
    "PALACE GARDENS",
};
/* one line about each world */
static const char* const world_lines[6] = {
    "BLOSSOMS ON THE BREEZE AND HAY IN THE BURROW. BUT SOMETHING IS DIGGING UNDER THE LAWN...",
    "VINES, WATERFALLS AND OLD STONE STEPS. THE STONE FEATHERED SERPENT GUARDS THE TEMPLE.",
    "RAKED SAND, RED BRIDGES AND QUIET PONDS. WATCH OUT FOR THE GIANT TANUKI!",
    "HOT SAND, COOL PALMS AND PYRAMIDS ON THE HORIZON. THE SPHINX HAS A RIDDLE READY.",
    "SNOWY PINES UNDER A DANCING SKY. SOMEWHERE IN THE COLD, THE ICE TROLL IS WAITING.",
    "FOUNTAINS, MOSAICS AND GOLDEN DOMES. THE TIGER MAHARAJA RULES HERE.",
};
/* the boss of each world */
static const char* const boss_names[6] = {
    "GIANT MOLE",
    "FEATHERED SERPENT",
    "GIANT TANUKI",
    "SPHINX",
    "ICE TROLL",
    "TIGER MAHARAJA",
};
/* the treasure of each world (four of each) */
static const char* const treasure_names[6] = {
    "GOLDEN ACORN",
    "SUN MASK",
    "JADE LOTUS",
    "GOLDEN SCARAB",
    "ICE CRYSTAL",
    "JEWEL CROWN",
};
/* the critter of each world */
static const char* const critter_names[6] = {
    "SCARAB",
    "FROG",
    "CRAB",
    "SCARAB",
    "ICE BEETLE",
    "JEWEL BEETLE",
};
/* what is special about it */
static const char* const critter_tips[6] = {
    "THE SCARAB NEVER LEAVES ITS ROUTE.",
    "THE FROG SITS STILL, THEN HOPS. DON'T STAND NEXT TO IT FOR LONG.",
    "THE CRAB PINCHES FAST. NEVER WAIT NEXT TO IT!",
    "THE SCARAB NEVER LEAVES ITS ROUTE.",
    "NEXT TO AN ICE BEETLE YOU GO NUMB: YOUR NEXT STEP IS SLOW.",
    "THE JEWEL BEETLE LEAVES NO TRAIL: WATCH WHERE IT WALKS.",
};
/* the guinea pigs */
static const char* const pig_names[5] = {
    "YZMA",
    "CHICHA",
    "KRONK",
    "ZOEF",
    "PEPPER",
};
/* who they are */
static const char* const pig_about[5] = {
    "FEARLESS AND CURIOUS. SNIFFS AT EVERYTHING.",
    "PLAYFUL AND QUICK. POPCORNS WITH JOY.",
    "SLY, AND WALKS LIKE THE BOSS.",
    "QUIET AND WITHDRAWN. TAKES IT ALL IN.",
    "SHY BUT LIGHTNING FAST.",
};
/* their skill */
static const char* const pig_skill[5] = {
    "TRAIL SNIFFER",
    "POPCORN",
    "BOSS PUSH",
    "CALM EYE",
    "QUICK SHADOW",
};
/* and what it does */
static const char* const pig_skilltext[5] = {
    "VEGETABLES AND TREASURES SPARKLE.",
    "THE QUICKEST STEPS OF ALL.",
    "GROWLS WHEN HE SHOVES A BOULDER.",
    "MARKS STUCK BOULDERS. 2 MOVES MORE FOR 3 STARS.",
    "QUICK STEPS, AND THE CLOCK RUNS SLOWER.",
};
/* four lines per guinea pig for the level card */
static const char* const pig_lines[20] = {
    "YZMA PICKS UP THE TRAIL...",
    "YZMA SMELLS SOMETHING TASTY!",
    "YZMA TILTS HER HEAD, CURIOUS.",
    "YZMA SCOUTS THE GARDEN.",
    "CHICHA POPCORNS WITH JOY!",
    "CHICHA HAS THE ZOOMIES!",
    "CHICHA DOES A HAPPY SPIN.",
    "CHICHA BOUNCES WITH IMPATIENCE.",
    "KRONK CLAIMS THE GARDEN.",
    "KRONK STARES AT THE BOULDERS...",
    "KRONK WALKS IN LIKE THE BOSS.",
    "KRONK PUFFS HIS CHEST. GRRR.",
    "ZOEF RESTS LIKE A LITTLE LOAF.",
    "ZOEF BLINKS SLOWLY. NO HURRY.",
    "ZOEF GIVES A QUIET YAWN.",
    "ZOEF KEEPS TO HIMSELF.",
    "PEPPER STARTLES... AND IS READY.",
    "PEPPER PEEKS AROUND CAREFULLY.",
    "PEPPER DARTS OFF LIKE A SHADOW.",
    "PEPPER FREEZES AND SCANS.",
};
static const uint8_t world_critter[WORLD_COUNT] = {2, 0, 1, 2, 3, 4}; /* its picture: SP_L_FROG + this */
