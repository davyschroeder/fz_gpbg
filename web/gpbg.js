/* Guinea Pig Boulder Garden for the Flipper Zero (128x64, 1-bit), playable in the browser.
   The same 72 levels in six worlds as the PC game: eat all the vegetables, then push every boulder onto a goal.
   The Flipper version (C) lives in github.com/davyschroeder/fz_gpbg. Same levels, same rules, same pictures:
   the game below is written like gpbg.c, function for function; the part for the page comes after it.
   The data block is made by tools/make_data.py in that repository: do not edit it by hand. */
{
/*DATA-BEGIN*/
const D={"SP":{"L_BOULDER":0,"L_BOULDER_GOAL":1,"L_GOAL":2,"L_CARROT":3,"L_LETTUCE":4,"L_PEPPER":5,"L_WATER":6,"L_GEM":7,"L_CAT":8,"L_CAT_ON":9,"L_BUTTON":10,"L_SHADOW":11,"L_PIG_A":12,"L_PIG_B":13,"L_FROG":14,"L_CRAB":15,"L_SCARAB":16,"L_ICEBEETLE":17,"L_JEWEL":18,"S_BOULDER":19,"S_BOULDER_GOAL":20,"S_GOAL":21,"S_CARROT":22,"S_LETTUCE":23,"S_PEPPER":24,"S_WATER":25,"S_GEM":26,"S_CAT":27,"S_CAT_ON":28,"S_BUTTON":29,"S_SHADOW":30,"S_PIG_A":31,"S_PIG_B":32,"S_FROG":33,"S_CRAB":34,"S_SCARAB":35,"S_ICEBEETLE":36,"S_JEWEL":37,"STAR":38,"STAR0":39,"MINISTAR":40,"MINISTAR0":41,"LOCK":42,"HEART":43,"HEART0":44,"SKULL":45,"ARROW_L":46,"ARROW_R":47,"SNOW":48,"CAGE":49,"BIGBOULDER":50,"YZMA_LA":51,"YZMA_LB":52,"YZMA_SA":53,"YZMA_SB":54,"CHICHA_LA":55,"CHICHA_LB":56,"CHICHA_SA":57,"CHICHA_SB":58,"KRONK_LA":59,"KRONK_LB":60,"KRONK_SA":61,"KRONK_SB":62,"ZOEF_LA":63,"ZOEF_LB":64,"ZOEF_SA":65,"ZOEF_SB":66,"PEPPER_LA":67,"PEPPER_LB":68,"PEPPER_SA":69,"PEPPER_SB":70,"YZMA_BIG":71,"CHICHA_BIG":72,"KRONK_BIG":73,"ZOEF_BIG":74,"PEPPER_BIG":75,"BOSS_MOLE":76,"BOSS_SERPENT":77,"BOSS_TANUKI":78,"BOSS_SPHINX":79,"BOSS_TROLL":80,"BOSS_TIGER":81},"sprs":[[0,8,8],[64,8,8],[128,8,8],[192,8,8],[256,8,8],[320,8,8],[384,8,8],[448,8,8],[512,8,8],[576,8,8],[640,8,8],[704,8,8],[768,8,8],[832,8,8],[896,8,8],[960,8,8],[1024,8,8],[1088,8,8],[1152,8,8],[1216,6,6],[1252,6,6],[1288,6,6],[1324,6,6],[1360,6,6],[1396,6,6],[1432,6,6],[1468,6,6],[1504,6,6],[1540,6,6],[1576,6,6],[1612,6,6],[1648,6,6],[1684,6,6],[1720,6,6],[1756,6,6],[1792,6,6],[1828,6,6],[1864,6,6],[1900,7,7],[1949,7,7],[1998,5,5],[2023,5,5],[2048,5,7],[2083,5,5],[2108,5,5],[2133,7,7],[2182,3,5],[2197,3,5],[2212,5,5],[2237,34,2],[2305,14,14],[2501,8,8],[2565,8,8],[2629,6,6],[2665,6,6],[2701,8,8],[2765,8,8],[2829,6,6],[2865,6,6],[2901,8,8],[2965,8,8],[3029,6,6],[3065,6,6],[3101,8,8],[3165,8,8],[3229,6,6],[3265,6,6],[3301,8,8],[3365,8,8],[3429,6,6],[3465,6,6],[3501,30,16],[3981,30,16],[4461,30,16],[4941,30,16],[5421,30,16],[5901,28,22],[6517,28,22],[7133,28,22],[7749,28,22],[8365,28,22],[8981,28,22]],"px":"..XXXX...XX.XXX.XX.XXXXXX.XXXXXXXXXXXXXXXXXXXXXX.XXXXXX...XXXX....XXXX...XXXXXX.XXX..XXXXX.XX.XXXX.XX.XXXXX..XXX.XXXXXX...XXXX...........XX..XX..X....X..................X....X..XX..XX..............X.X......X....XXX.X..XXXXX..XXXXX...XXXX...XXXX....XX........XXXX...X.XX.X.X.X..X.XXX.XX.XXX.X..X.XX..XX..X.X....X...XXXX......X......XX....XXXXXX.XX.XX.XXXX.XX.XXXX.XX.XXXXXXXXXX.XX..XX.....X.......X......XXX.....X.X....X...X...X.X.X...XX..X....XXX............XXXX...X.XX.X.XXXXXXXX.X.XX.X...X..X.....XX...........X......XX......XX......XXX....XX.XXXXXX....XX......XX....XXXXXX...XXXX...XX.XXX.XX.XXXXXXXXXXXXXXXXXXXXX.XXXXXX....XX....XXXXXX..........XXXXXX..X....X..X.XX.X..X.XX.X..X....X..XXXXXX...........XX.X...X....X.X..............XX..............X.X....X...X.XX...............XX..XXXXXX.XooXoXXXXoooXXoXXooXoXXX.XXXXXX..X.X.X...............XX..XXXXXX.XooXoXXXXoooXXoXXooXoXXX.XXXXXX...X.X.X..........XX..XX.XoXXXXoXXXXXXXXX.XXXXXX.XX.XX.XXX.X..X.X........X......XXX....XX.X.XX.X..XXXXXX.XXoXXoXX.XXXXXX.X.X..X.X..........X..X.....XX....XXXXXX.X.XXXX.X.XXooXX.XXXooXXX.XXXXXX.X.X..X.X.X....X...XXXX..XXXooXXX.XoXXoX.XXXooXXX.XoXXoX...XXXX...X....X....XX...X.XXXX.X.XXooXX.XXoXXoXX.XXooXX.X.XXXX.X...XX............XXXX.XX.XXXX.XXXXXXXXXXXXXXXX.XXXX..XXXX.XXXXXXXX..XXXX..XXXXXXXX.XXXX.XX..XXX....X............X....XXX..XX....X....X.X..XXX..XXX..XXX...X......XXXX.X.XX.XXX..XXX.XX.XX....X.XXXX...XX...XXXX.X.XX.XX.XX.XXXXXXX.X..X...X.....X....XXX..X...X.X.X.X..XXX.........XXXX.X.XX.X.XXXX...XX........X....XX....XXX..XX.XXXX...XX...XXXX..XXXX.XX.XXXXXXXXX.XXXX...XX...XXXX........XXXX..X..X..X..X..XXXX.........XX...X..X.X..........X.X..X...XX......X..XXXX.XoXXXXXooXoX.XXXX..X.X......X..XXXX.XoXXXXXooXoX.XXXX...X.X..X..X.XXXXXXXoXXoX.XXXX.XX..XX......X....XX.XX.X.XXXX.XoXXoX.XXXX.X.XX.X.X..X...XX..XXXXXX.XooX.XXXXXX.X..X.X.XX.X.XXXX.XXooXXXXooXX.XXXX.X.XX.X..XX..XXXXXX.XooX..XooX.XXXXXX..XX.....X......X...XXXXXXX.XXXXX...XXX...XX.XX..X...X....X......X...XXX.XXX.X...X...X.X...X.X.X..X...X...X..XXXXX.XXX..X.X........X..XX.XX.X.X..X.X.......XXX.X...XX...XXXXXXXX.XXXX.XXXXXXX.X.X.XXXXXXXXXX.XXX...X...X.X.X.X.XX...X.X.X...X....XXX...XXXXX..X.X.X..XXXXX...X.X...X.X.X..........X.XXXXX.XX..XX..XX.XXXXX.X..X.X.X.XXX.XX.XX.XXX.X.X.XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXoXoooXoooXoooXoooXoooXoooXoooXooX....XXXXXX......XXXX..XXXX...XXX.XXXXXXXX..XX.XXXXXXXXX.XX.XXXXXXXXXXXXX.XXXXXXXXXXXX.XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX.X.XXXXXXXXXX.X..XXXXXXXXXXXX...XXXXXXXXXX......XXXXXX.................XX..XXXXXX.XooXoXXXXoooXXoXXooXoXXX.XXXXXX..X.X.X...............XX..XXXXXX.XooXoXXXXoooXXoXXooXoXXX.XXXXXX...X.X.X.....X..XXXX.XoXXXXXooXoX.XXXX..X.X......X..XXXX.XoXXXXXooXoX.XXXX...X.X..............XX..XXXXXX.XooooooXXoooooXXXooooooX.XXXXXX..X.X.X...............XX..XXXXXX.XooooooXXoooooXXXooooooX.XXXXXX...X.X.X.....X..XXXX.XooooXXoooXX.XXXX..X.X......X..XXXX.XooooXXoooXX.XXXX...X.X..............XX..XXXXXX.XXoooXoXXoXoooXXXXoooXoX.XXXXXX..X.X.X...............XX..XXXXXX.XXoooXoXXoXoooXXXXoooXoX.XXXXXX...X.X.X.....X..XXXX.XoooXXXXoXXX.XXXX..X.X......X..XXXX.XoooXXXXoXXX.XXXX...X.X..............XX..XXXXXX.XooooooXXoooooXXXooooooX.XXXXXX.X.X.X.X..............XX..XXXXXX.XooooooXXoooooXXXooooooX.XXXXXX..X.X.X.X....X..XXXX.XooooXXoooXX.XXXX.X.X.X.....X..XXXX.XooooXXoooXX.XXXX..X.X.X.............XX..XXXXXX.XooXXXXXXooXXXoXXooXXXXX.XXXXXX..X.X.X...............XX..XXXXXX.XooXXXXXXooXXXoXXooXXXXX.XXXXXX...X.X.X.....X..XXXX.XoXXXXXoXXoX.XXXX..X.X......X..XXXX.XoXXXXXoXXoX.XXXX...X.X....................XX.XX...........XXXXXXXXXXXXXX..XXXX........XXoooooooXoXoXoXXXXXXX.......XooooooooXoXoXoXXXXXXXXXo....XooooooooooXoXoXoXXXXXXXXoX...XoooooooooXoXoXoXXXXXXXXXooX.XoooooooooooXoXoXoXXXXXXooooX.XooooooooooXoXoXoXXXXXXXooXooXXoooooooooooXoXoXoXXXXXXXXXXXXXooooooooooXoXoXoXXXXXXXXXXXXXXoooooooooooXoXoXoXXXXXXXXXXX..XoooooooooXoXoXoXXXXXXXXXX....XooooooooooXoXoXoXXXXXXX.......XXoooooooXoXoXoXXXXXX...........XXXXXXXXXXXXXXXXX.............XX..XX......XX..XX..............................XX...........XXXXXXXXXXXXXX..XXXX........XXooooooooooooooXXXXXX.......XoooooooooooooooooooooXXX....XoooooooooooooooooooooooooX...XooooooooooooooooooooooooooX.XoooooooooooooooooooooooXXooX.XoooooooooooooooooooooooXXoooXXooooooooooooooooooooooooooXXXXoooooooooooooooooooooooooXXXXXoooooooooooooooooooooooooXXX..XoooooooooooooooooooooooXX....XoooooooooooooooooooooXX.......XXooooooooooooooooXXX...........XXXXXXXXXXXXXXXXX.............XX..XX......XX..XX..............................XX...........XXXXXXXXXXXXXX..XoXX........XXoXoXoXoooooooXXXXXoX.......XXoXoXoXoooooooooXoXoXXXX....XXoXoXoXoXoooooooXoooooXoXX...XoXoXoXoXoooooooooXoooXoXoXX.XoXoXoXoXoXoooooooXoXoXoXXXoX.XXoXoXoXoXoooooooooXoXoXXXoXoXXoXoXoXoXoXoooooooXoXoXoXoXoXXXXoXoXoXoXoooooooooXoXoXoXoXoXXoXoXoXoXoXoooooooXoXoXoXoXXX..XoXoXoXoXoooooooooXoXoXoXX....XXoXoXoXoXoooooooXoXoXXX.......XXoXoXoXoooooooooXXXX...........XXXXXXXXXXXXXXXXX.............XX..XX......XX..XX..............................XX...........XXXXXXXXXXXXXX..XXXX........XXooooooooooooooXXXooX.......XoooooooooooooooXoXoooXXX....XooooXooooooooooooXoXoooooX...XoooooooooXooooooooXoXoooooX.XoooooXoooooooooXoooooooXXooX.XooooooooooXooooooooooooXXoooXXoooooXoooooooooXooooooooooXXXXooooooooooXoooooooooooooooXXXXoooooXoooooooooXooooooooooXX..XoooooooooXoooooooooooooXX....XooooooooooooooXooooooXX.......XXooooooooooooooooXXX.........XXXXXXXXXXXXXXXXXXX............XXXXXXXX.X.X.XX..XX...........................X..XX...........XXXXXXXXXXXXXX.XXXXX........XXooooooXXXXXXXXXXXXXX.......XooooooooXXXXXXXXXoXXXXXX....XoooooooooXXoXXXXXXXoXXXXXX...XoooooooooXXXoXXXXXXXoXXXXXX.XooooooooooXXXXoXXXXXXXXooXXX.XooooooooooXoXXXoXXXXXXXooXXXXXooooooooooXXoXXXXXXXXXXXXXXXXXooooooooooXXXoXXXXXXXXXXXXXXXXooooooooooXXXXoXXXXXXXXXXXXX..XoooooooooXoXXXXXXXXXXXXXX....XoooooooooXXoXXXXXXXXXXX.......XXoooooooXXXXXXXXXXXX...........XXXXXXXXXXXXXXXXX.............XX..XX......XX..XX..............................................XXXXXXXX.................XXXXXXXXXXXXXX............XXXXXXXXXXXXXXXXXX.........XXXXXXXXXXXXXXXXXXXX.......XXXXXXXXXXXXXXXXXXXXXX......XXXXXooXXXXXXXXooXXXXX.....XXXXXXooXXXXXXXXooXXXXXX....XXXXXXXXXXXXXXXXXXXXXXXX....XXXXXXXXXooooooXXXXXXXXX....XXXXXXXXooooooooXXXXXXXX...XXXXXXXXXooXXXXooXXXXXXXXX..XXXXXXXXXoooXXoooXXXXXXXXX.XXXXXXXXXXXooooooXXXXXXXXXXXXoXXXXXXXXXXXXXXXXXXXXXXXXoXXoXoXXXXXXXXXooXXXXXXXXXoXoXXoXoXoXXXXXXXooXXXXXXXoXoXoX..XoXoXXXXXXXXXXXXXXXXoXoX......XoXXXXXXXXXXXXXXXXoX..........XXXXXXXXXXXXXXXX...................................................................X...X...XX...X...X.........XX..XX..XXXX..XX..XX....X...XX..XX..XXXX..XX..XX...XXX..XXX.XXX.XXXX.XXX.XXX..XXXXX.XXXXXXXXXXXXXXXXXXXX.XXX.XXXXXXXXXXXXXXXXXXXXXXXXXX..XXXXXXXXXXXXXXXXXXXXXXXXXX...XXXXooooXXXXXXXXooooXXXX....XXXooXXooXXXXXXooXXooXXX....XXXXooooXXXXXXXXooooXXXX.....XXXXXXXXXXXXXXXXXXXXXX......XXXXXXXXXXXXXXXXXXXXXX.......XXXXXXXooXXooXXXXXXX........XXXXXXXXXXXXXXXXXXXX.........XXXXXXXXXXXXXXXXXX..........XoXoXoXoXXoXoXoXoX...........XXXXXXXXXXXXXXXX.............XXXXXXXXXXXXXX................XXXXooXXXX...................XXXooXXX.....................XXooXX.....................XX....XX........................................XXX..................XXX...XXXXX....XXXXXXXX....XXXXX..XXoXXX.XXXXXXXXXXXX.XXXoXX..XXooXXXXXXXXXXXXXXXXXXooXX...XXXXXXXXXXXXXXXXXXXXXXXX....XXXXXXXXXXXXXXXXXXXXXXXX...XXXXoooooXXXXXXXXoooooXXXX..XXXoooXXooXXXXXXooXXoooXXX.XXXXooXXXXoXXXXXXoXXXXooXXXXXXXXXooXXooXXXXXXooXXooXXXXXXXXXXXooooooooooooooooXXXXXX.XXXXXXXooooXXXXooooXXXXXXX..XXXXXXXXoooXXXXoooXXXXXXXX...XXXXXXXXooooooooXXXXXXXX....XXXXXXXXXooooooXXXXXXXXX.....XXXXXXXXXXooXXXXXXXXXX.......XXXXXXXXXXXXXXXXXXXX..........XXXXXXXXXXXXXXXX..............XXXXXXXXXXXX..........................................................................XXXXXXXX................XXXXXXXXXXXXXXXX..........XXXXXXXXXXXXXXXXXXXX.......XXXooooooooooooooooXXX.....XXXooXXXXXXXXXXXXXXooXXX....XXooXXXXXXXXXXXXXXXXooXX...XXXoXXXXXXXXXXXXXXXXXXoXXX..XXooXXooooXXXXXXooooXXooXX..XXoXXXoXXoXXXXXXoXXoXXXoXX.XXXoXXXXXXXXXXXXXXXXXXXXoXXXXXooXXXXXXXXXooXXXXXXXXXooXXXXoXXXXXXXXXXooXXXXXXXXXXoXXXXoXXXXXXXXXooooXXXXXXXXXoXXXXoXoXXXXXXXXXXXXXXXXXXoXoXXXXoXooXXXXooooooooXXXXooXoXXXooXXooXXXXXXXXXXXXXXooXXooXXoXXXXooXXXXXXXXXXXXooXXXXoXXoXXoXXoooXXXXXXXXoooXXoXXoXXoXXooXXXooooooooooXXXooXXoXXXXXXooXXXXXXXXXXXXXXooXXXXX........................................................X..........................XXX........................XXXXX......XXXXXXXXXX......XXX.XXX...XXXXXXXXXXXXXX...XXX..XXXX.XXXXXXXXXXXXXXXX.XXXX...XXXXXXXXXXXXXXXXXXXXXXXX....XXXXXXXXXXXXXXXXXXXXXXXX....XXXoooooXXXXXXXXoooooXXX...XXXXXXooXXXXXXXXXXooXXXXXX..XXXXXXooXXXXooXXXXooXXXXXX..XXXXXXXXXXXooooXXXXXXXXXXX.XXXXXXXXXXXXooooXXXXXXXXXXXXXXXXXXXXXXXooooooXXXXXXXXXXXXXXXXXXXXXXooooooXXXXXXXXXXX.XXXXXXXXXXXXXXXXXXXXXXXXXX..XXXoXXXXXXXXXXXXXXXXXXoXXX...XXooXooooooooooooooXooXX....XXooXXXXXXXXXXXXXXXXooXX.....XXoXXXXXXXXXXXXXXXXoXX.......XXXXXXXXXXXXXXXXXXXX..........XXXXXXXXXXXXXXXX.............................................XXXXXX....................XXXooooXXX...........XX....XXXXooooXXXX....XX...XXXX.XXXXXXXXXXXXXXXX.XXXX..XXoXXXXXXXXXXXXXXXXXXXXoXX..XXoXXXXXoXXXXXXXXoXXXXXoXX...XXXXXXooXXoXXoXXooXXXXXX....XXXooooXXXoXXoXXXooooXXX...XXXXoXXoXXXXXXXXXXoXXoXXXX..XooXooooXXXXooXXXXooooXooX.XXXXXXXXXXXXooooXXXXXXXXXXXXXoooXXXXXXXooooooXXXXXXXoooXXXXXXXXXXXXoXXXXoXXXXXXXXXXX.XoooXXXXXXooXXooXXXXXXoooX..XXXXXXXXooXooooXooXXXXXXXX...XooXXXXXooooooooXXXXXooX....XXXXXXXXXXXXXXXXXXXXXXXX.....XXXXXXoXoXooXoXoXXXXXX.......XXXXXXXXXXXXXXXXXXXX..........XXXXXXXXXXXXXXXX..............................................................","font":[0,8338,0,0,0,21157,27306,18,17556,5265,2728,1488,5120,448,8192,4772,31599,29850,29347,14499,18925,14543,31694,9383,31727,14831,1040,0,17492,3640,5393,8355,0,23530,15083,25166,15211,29391,4815,27470,23533,29847,11044,23277,29257,23549,23403,11114,4843,27498,23275,14478,9367,31597,11117,24557,23213,9389,29351,29437],"levels":[[9,9,15,20,0,0,255,0],[9,9,16,20,0,0,255,81],[9,9,22,20,0,0,255,162],[9,9,31,25,0,0,255,243],[9,9,29,25,0,0,255,324],[9,9,25,25,0,0,255,405],[9,9,27,25,0,0,255,486],[9,9,26,30,0,0,255,567],[9,9,30,30,0,0,255,648],[9,9,26,25,0,0,255,729],[9,9,39,35,0,0,255,810],[11,9,0,0,1,0,0,891],[12,8,29,30,0,1,255,990],[12,8,24,30,0,1,255,1086],[12,8,34,35,0,1,255,1182],[11,11,34,35,1,1,255,1278],[9,9,43,40,1,2,255,1399],[11,9,38,40,1,3,255,1480],[11,11,41,40,1,4,255,1579],[11,9,38,50,1,5,255,1700],[11,9,35,45,1,6,255,1799],[13,9,48,55,1,7,255,1898],[13,11,77,65,1,8,255,2015],[13,10,0,0,1,9,1,2158],[8,9,31,45,1,10,255,2288],[8,8,25,35,0,11,255,2360],[8,9,56,60,1,11,255,2424],[11,9,100,65,1,12,255,2496],[12,9,66,55,1,13,255,2595],[12,9,71,60,2,14,255,2703],[12,8,50,50,2,16,255,2811],[10,8,46,45,1,18,255,2907],[9,8,94,75,2,19,255,2987],[10,10,87,70,2,21,255,3059],[12,9,78,70,2,23,255,3159],[13,9,0,0,2,25,2,3267],[10,9,74,65,1,27,255,3384],[11,10,73,60,1,28,255,3474],[11,9,64,55,1,29,255,3584],[13,11,57,75,2,30,255,3683],[13,11,77,75,2,32,255,3826],[11,9,37,45,1,34,255,3969],[12,10,128,85,2,35,255,4068],[13,9,118,80,1,37,255,4188],[12,9,104,95,2,38,255,4305],[12,10,129,90,2,40,255,4413],[13,9,129,120,2,42,255,4533],[13,9,0,0,2,44,3,4650],[11,8,96,75,2,46,255,4767],[11,10,93,85,2,48,255,4855],[10,8,99,80,1,50,255,4965],[10,8,79,70,2,51,255,5045],[11,9,108,80,1,53,255,5125],[10,10,93,85,3,54,255,5224],[12,9,125,90,1,57,255,5324],[10,10,122,90,1,58,255,5432],[11,11,115,85,1,59,255,5532],[12,11,110,80,1,60,255,5653],[11,11,151,95,1,61,255,5785],[13,10,0,0,3,62,4,5906],[13,9,114,90,2,65,255,6036],[10,9,86,80,2,67,255,6153],[12,8,134,100,2,69,255,6243],[11,9,94,70,2,71,255,6339],[13,9,151,105,1,73,255,6438],[13,9,208,135,3,74,255,6555],[11,11,129,100,3,77,255,6672],[12,9,153,115,0,80,255,6793],[13,11,132,100,3,80,255,6901],[10,9,117,100,1,83,255,7044],[11,10,106,85,3,84,255,7134],[13,11,0,0,3,87,5,7244]],"maps":"##########v......##.......##c#G#...##.B.....##....#..##....P..##.......####################...G..v##...#...##....B#.##..#....##..P....##.......##......c####################R..v...##...#...##.....#.##.....P.##.....B.##....#..##c.r.G..####################..P....##.......##G.....w###B#..#.##.......##.#B....##.v.G..c####################r.#...c##.......##..##...##..P....##..G....##.B#..B.##..v...G####################......R##....#..##.#B....##P......##...G.#.##..##B..##..vG..c####################..G..c.##r..B.#.###..B...##.G##...##v#..P..##.......##.......####################c.....v##.rB....##G#.....##..#....###......##..#B.#.##...P..G####################v..P...##.......##..#...###..#..Bw##......G##.#.#B#.##G....cR####################.......##....#..##.r#.P.###c#....G##.....#.##.#B.B..##vG....w####################rGc....##...#G#.##.#...B.##.....#.###..#.B.##......P##v......######################...K.K..R##.........##.#...#...##.........##.........##....T....###.......## ######### ######      #....###    #..#...###  #P.....Bc######.......G#  ###v...B.#    ###r..G#      ############      #....###    #.....P###  #.....B..######G..#G..v#  ###cB....#    ###...r#      ############      #GP..###    #......###  #...B#...######..B....v#  ###c.....#    ###G.wR#      ######   #####      #G.c#      #.#B#   ####.B.#####......#..##.......P.##G........#####...####   #...#      #v..#      #####     #####    #r..#  ###...####G......##.##....##cB...P.####B..###  #v.G#    #####     #####     ##...##   ##..B..## ##P.#...G###..G#..#.r###c.B..BR## ##..#..##   ##.vG##     #####      #####      #r.c#      #.#.#   ####...#####v....GPG.##.B..B#.#.##..G......#####B..####   #...#      #...#      #####      #####     ##.w.##   ##..#..## ##.B..#B.###G....GP..###c..##B.## ##v....##   ##G..##     #####      #####     ##w.R##   ##.B#.v## ##.....G.###..B#.#...###P...#G.## ##cB..###   ##..G##     #####   ##############..GP.#.....##..#..G.....##..#######B.##.B#     #..##..#######B.##r#.........##.v.....#G.c############################.P.........##.#G........##..#######.###..#     #..##.##     #B.##..#     #..##.B#######B###...........##v....G.G..c############################...K...K..R##...........##..#......#.##....#......###..........##...........##.....T.....###.........## ########### #########G.....##...P.G##...B..##...B####.B.r#  #c#c##  #.vG#   #####   #########G....v##w.BBB.##...P.G##....####c#r##  #G..#   #####   #########G...Rc##.B.BB.##......##.....c##...r.###G#G.## #v.P.#  ######  ############c..v#..G.##..B.B..#r##....#...G##....#G#..##.........##..B.#....##...c#P...############     #############....r##...##...#G##....P.#...##..BB#.B...##G...#.....##........Gc##v...#############      #######     #..G.G##    #..##P.######......B...##rB........##...G#.....######..#.BR#    #v....c#    ##############      #v...########G.#.G..P.G##..#.##....##..B.##B...##..r###.B..########c..c#      ###########     #P.#####  #G....G####...#...G####BBr...##.B.c...v##r..###########     ######   ##..w#####.B....v##P.#B#..##G##.c..##.B...r.##G...R.G#####################G...G..c##......#.##.B#.....##...##..###.P.##.rG##..#.....##.B.B....##.......v########################G.....r..G##..........##v#.....#..##.#.####...##..B.B.P...##.B........##c.....#G.r###########################...K...K..R##...........##....#..##..##...........###.......#..# #....T....## #.........#  ########### ###########.....vGc##.B......##r......v####B...###  #.G#G#    #BP..#    #....#    ######  ############G.cG....r##..#..P.B.##v.G......#####..B####   #...#      #.vB#      #...#      #c..#      #####   ############v......rG##.BB.B..#c##..P....GR####....####  #....#     #....#     #.G.r#     ######       #####       ##...##     ##G....##   ##..G#...## ##....#v.B.###..#...##.BP###..#.....r## ##...c.Br##   ##.....##     ##G..##       #####        #####       ##v.r##     ##...Bc##   ##.B#.#..## ##P.......G###..B.#.#...r###...G....G## ##..#.#..##   ##.....##     ##...##       #####       #####     ##Rc.##   ##vB...## ##rB.#...###P.B.#....###c..G..### ##..#.G##   ##..G##     #####   #####  ######c..#  #..r##..B#  #...##...####G..##.....#....##.....GP.#.##...####.#.##.BB#  #.B.##G.r#  #v.G######  ##########   ######v.c#   #..G##.B.#####..w##rB.......B.##.v.#....B#.##...#####P#G##..G#   #...##G.c#   #...######   ##############   #v..G...#   #...#...#   ##..G...#   #####.######   #rB.PBR.#   #...B#B.#   #G.G.v.c#   ##############  ######v..#  #v.G##...#  #...##..#####.B.##...#.....###....Bc..B.##...####.#r##..w#  #PB.##G.r#  #G.G######  ###############   #.c...#.r#   #.B##.Br.#   #..B....v#   #####..######   #G...G..G#   #...##.B.#   #G...P...#   ########################...K.K.K..R##...........##..#.......####..#....#..##...#.......##.....T.#..####.........#  ########### ##### ######P..# #G.c##.BB# #...##...###G..##...G.....##..B#v.cB.##G..r.v..v################# ######GrG# #...##...# #...##...# #c..##.B.# ##.###v..###...##.v..v#.#G##.B.BB....##v.#.P...G#######################G.G##..G##...##.B.##...##.BP##....c.B.##...r#rB.##G.R.v.c.######################PG.Gr.v.##..B..#..##..r..BBr##G...#...##......B######G..c#    ######  ######     #v..G#######B...B..r##........G##..#..BPB.##......#####..G##.#   #r..vGc#   ########   ###########.r...c.G##c#...G#.##.#..B.BP##G#...#####..G..#   #....B#   #.Bc..#   #Rv...#   #######   #########   #G.G#..c#   #......G#   ##.rB...#   #####..#####   #PB.rBv.#   #.#.#.B.#   #..G...r#   #########  ######    #....#  ###.#.G####...#...r##P....G#G##.#B#..v.##.B.....c####BB..###  #v.rG#    ######  ########   #...#.G#   #......#   #...#.c#   #.G...##   ####..#####   #G#v..r#   #...BB.#   #.B.BP.#   #Rv..cG#   #################   #c..c..G#   #.rB..B.#   #r...##G#   #Gv.....#   #####..#####   #G..P...#   #..#....#   #.#..BB.#   #r.....w#   #########   #####      #G.G#      #...#   ####r.######.c....#.r##..B#.....##.B..B...v#####v#G####   #.B.#      #G.P#      #####   ##############...K.K.K..R##...........##...###.....##.......##..##..........###......#..## ##....T....#  #.........#  ########### ##############v.......c.G##.......#G.w##..#....G#..##...P....G..##..#.#B.##v.##.B.B.....B.##v.......r.c#########################.G.G....##G#..#...##........##...##rBv##P..#.Bv.##.#..vBB.##.G...c.c###########      #############r..v##...c##G..G##.B.RcB....##.r..##...G##vB#B......##G..P#############      ############G...G...v##....#.PB.##..#...#B.##...G#....##..#..B#..##.B.#..c..##v..r.r.vG##################       #G..G#########.BBP..B.B.r##....##.....##.....r..#G###....##....G##.v.v##.....########r...c#      ##############      #..P.v########...B.B.BrBR##...#G#.v.vG##.....#...#.##........#..##G...G#.....########c...c#      ###################..#G..#..##......G.w##..#...#G###........G###.B......##rBB......##.c#v..#..##cBP.#....##.r.v.....#################  ######Gw.#  #..r##...####BB.##.#G.G#...v##.....B..c.##..#...#c..##...####.Bv##G.P#  #c..######  ##########   ######G..#   #rRv##.cB#   #...##G#.#####...##....B..#...##.P#........##...B.......##.B.#####.#.##...#   #c.v##...#   #G.G######   ################.....#Gc##.B.BP...##.......G##.B.##...##..#.G#v.##.B#r.r.v##.......G################ ######.v.# #G.r##rB.###...##.B.#.P...##vB.#.....##...B.....##G#G###...##...# #...##c.v# #.G####### ###################...K.K.K..R##...........##..#....#...###.#........###...#.#...###...##......##..#........###....T..#.## #.........#  ########### ","patrols":[[5,0,69,[1,2,1,3,1,4,1,5,1,6]],[5,0,66,[4,4,4,5,4,6,4,7,4,8]],[4,1,66,[4,2,5,2,5,3,4,3]],[5,0,66,[6,2,6,3,6,4,6,5,6,6]],[5,0,66,[4,2,4,3,4,4,4,5,4,6]],[5,0,66,[4,2,4,3,4,4,4,5,4,6]],[5,0,66,[5,3,5,4,5,5,5,6,5,7]],[5,0,66,[6,6,7,6,8,6,9,6,10,6]],[5,0,66,[4,8,5,8,6,8,7,8,8,8]],[5,0,66,[11,3,11,4,11,5,11,6,11,7]],[3,0,61,[1,4,2,4,3,4]],[5,0,61,[2,3,3,3,4,3,5,3,6,3]],[5,0,61,[2,3,2,4,2,5,2,6,2,7]],[5,0,61,[2,3,2,4,2,5,2,6,2,7]],[5,0,61,[6,5,7,5,8,5,9,5,10,5]],[4,0,61,[6,7,7,7,8,7,9,7]],[5,0,61,[2,1,2,2,2,3,2,4,2,5]],[4,1,61,[9,4,10,4,10,5,9,5]],[4,1,61,[6,4,7,4,7,5,6,5]],[4,0,61,[3,2,4,2,5,2,6,2]],[3,0,61,[7,3,7,4,7,5]],[5,0,61,[6,2,6,3,6,4,6,5,6,6]],[5,0,61,[3,8,4,8,5,8,6,8,7,8]],[5,0,61,[2,7,3,7,4,7,5,7,6,7]],[5,0,61,[2,2,3,2,4,2,5,2,6,2]],[4,0,61,[11,2,11,3,11,4,11,5]],[4,0,61,[1,1,1,2,1,3,1,4]],[5,0,57,[3,3,4,3,5,3,6,3,7,3]],[3,0,57,[2,1,2,2,2,3]],[4,1,57,[5,4,6,4,6,5,5,5]],[5,0,57,[5,4,5,5,5,6,5,7,5,8]],[4,1,57,[7,2,8,2,8,3,7,3]],[5,0,57,[6,2,6,3,6,4,6,5,6,6]],[5,0,57,[8,3,8,4,8,5,8,6,8,7]],[5,0,57,[6,2,6,3,6,4,6,5,6,6]],[5,0,57,[2,2,2,3,2,4,2,5,2,6]],[4,1,57,[9,2,10,2,10,3,9,3]],[5,0,57,[3,3,4,3,5,3,6,3,7,3]],[4,1,57,[5,2,6,2,6,3,5,3]],[3,0,57,[1,2,2,2,3,2]],[5,0,57,[2,3,2,4,2,5,2,6,2,7]],[5,0,57,[5,4,6,4,7,4,8,4,9,4]],[4,0,57,[4,3,5,3,6,3,7,3]],[4,1,57,[5,5,6,5,6,6,5,6]],[5,0,57,[2,3,2,4,2,5,2,6,2,7]],[3,0,57,[9,5,9,6,9,7]],[5,0,52,[5,4,6,4,7,4,8,4,9,4]],[4,1,52,[1,4,2,4,2,5,1,5]],[5,0,52,[3,2,3,3,3,4,3,5,3,6]],[5,0,52,[8,1,8,2,8,3,8,4,8,5]],[5,0,52,[2,1,2,2,2,3,2,4,2,5]],[5,0,52,[2,5,3,5,4,5,5,5,6,5]],[4,1,52,[4,2,5,2,5,3,4,3]],[5,0,52,[4,1,4,2,4,3,4,4,4,5]],[5,0,52,[4,4,4,5,4,6,4,7,4,8]],[4,1,52,[1,5,2,5,2,6,1,6]],[4,1,52,[4,1,5,1,5,2,4,2]],[5,0,52,[1,2,2,2,3,2,4,2,5,2]],[5,0,52,[5,1,5,2,5,3,5,4,5,5]],[5,0,52,[1,2,2,2,3,2,4,2,5,2]],[5,0,52,[5,9,6,9,7,9,8,9,9,9]],[5,0,52,[5,5,6,5,7,5,8,5,9,5]],[5,0,60,[1,2,1,3,1,4,1,5,1,6]],[4,0,60,[7,5,8,5,9,5,10,5]],[3,0,60,[4,2,5,2,6,2]],[5,0,48,[1,2,1,3,1,4,1,5,1,6]],[5,0,48,[7,3,7,4,7,5,7,6,7,7]],[5,0,48,[4,3,5,3,6,3,7,3,8,3]],[4,1,48,[3,6,4,6,4,7,3,7]],[5,0,48,[8,1,8,2,8,3,8,4,8,5]],[3,0,48,[3,2,3,3,3,4]],[5,0,48,[2,1,2,2,2,3,2,4,2,5]],[4,0,48,[9,3,9,4,9,5,9,6]],[5,0,48,[8,2,8,3,8,4,8,5,8,6]],[5,0,48,[1,4,2,4,3,4,4,4,5,4]],[5,0,48,[7,6,8,6,9,6,10,6,11,6]],[3,0,48,[7,4,8,4,9,4]],[5,0,48,[6,2,6,3,6,4,6,5,6,6]],[5,0,48,[8,4,8,5,8,6,8,7,8,8]],[5,0,48,[2,1,2,2,2,3,2,4,2,5]],[5,0,48,[6,5,7,5,8,5,9,5,10,5]],[4,1,48,[10,2,11,2,11,3,10,3]],[3,0,48,[1,8,2,8,3,8]],[5,0,48,[1,2,1,3,1,4,1,5,1,6]],[5,0,48,[9,2,9,3,9,4,9,5,9,6]],[3,0,48,[7,5,7,6,7,7]],[3,0,48,[1,7,2,7,3,7]],[5,0,48,[7,4,8,4,9,4,10,4,11,4]],[4,0,48,[8,7,9,7,10,7,11,7]],[3,0,48,[1,1,1,2,1,3]]],"bosses":[[2,0,[4,1,6,1],[5,6],[0,32,64],[[21,15,21,21,19,23,23,23],[23,25,19,21,25,25,27,21],[23,23,27,27,29,31,31,27]]],[2,1,[4,1,8,1],[6,7],[96,128,160],[[23,19,21,21,21,23,23,23],[27,23,23,23,27,27,23,25],[21,21,25,27,29,29,25,29]]],[2,0,[4,1,8,1],[6,6],[192,224,256],[[22,26,14,22,16,18,24,26],[22,24,28,28,26,26,26,28],[34,30,32,32,26,28,30,28]]],[3,2,[4,1,6,1,8,1],[6,6],[288,336,384],[[26,34,28,28,36,32,32,34],[36,36,38,38,34,34,36,40],[36,40,40,42,46,46,48,48]]],[3,0,[4,1,6,1,8,1],[6,7],[432,480,528],[[37,39,41,41,43,47,43,41],[43,45,49,43,47,49,53,49],[57,59,55,57,53,53,61,67]]],[3,0,[4,1,6,1,8,1],[6,8],[576,624,672],[[36,32,34,36,38,36,42,44],[42,42,44,38,44,44,46,48],[50,56,60,44,52,56,50,54]]]],"drops":[3,3,8,2,4,5,5,3,3,3,7,4,3,3,7,5,7,4,8,2,2,2,4,5,3,5,8,3,2,5,5,3,3,4,6,4,2,4,8,3,6,5,7,4,5,4,6,5,3,4,7,6,3,5,7,5,2,2,2,4,7,6,8,2,6,4,8,6,6,5,8,5,8,2,8,6,2,5,6,5,2,2,2,6,3,6,8,6,2,6,3,4,7,5,8,6,2,2,7,3,4,5,8,5,2,2,8,6,6,2,10,4,3,5,6,3,4,7,10,2,2,3,5,3,2,3,6,4,3,4,9,5,6,4,10,4,7,5,10,2,6,4,9,5,5,3,9,7,5,3,10,6,6,5,9,5,2,5,8,6,8,6,9,3,7,4,7,6,7,3,9,7,5,6,9,6,5,5,10,7,2,3,3,5,3,7,4,4,2,4,3,5,6,2,10,2,3,3,10,2,4,5,6,2,5,4,10,2,5,4,6,3,3,3,6,4,2,4,7,3,2,2,10,4,4,6,7,5,3,6,6,3,4,5,8,5,3,3,10,6,5,5,9,4,6,3,10,6,2,4,5,4,2,6,7,4,2,4,8,5,2,2,2,4,3,5,8,6,3,6,9,4,2,3,3,5,2,5,5,5,2,6,5,5,9,4,10,6,2,2,5,3,7,3,2,2,5,3,10,4,4,6,5,3,7,3,7,3,8,4,9,3,2,2,7,5,10,4,5,3,7,4,10,6,5,5,8,4,10,3,5,5,10,2,10,4,3,5,7,3,8,4,2,2,3,6,7,4,3,5,5,3,7,3,2,2,3,5,8,4,5,5,9,3,10,5,6,4,10,2,10,5,7,3,7,5,10,6,3,5,5,4,7,4,8,4,9,3,10,5,5,5,8,5,10,6,3,6,7,5,10,4,4,6,10,2,10,5,3,5,6,4,10,5,3,5,6,4,10,6,8,4,10,3,10,6,3,5,9,3,10,6,3,3,5,4,7,3,2,4,7,3,10,4,2,6,7,4,10,3,2,3,4,4,10,3,2,3,7,3,8,6,3,3,7,3,8,7,2,2,3,6,10,3,2,4,3,3,6,5,2,6,3,4,7,3,4,7,6,5,10,4,3,7,4,4,6,4,4,4,4,7,9,3,3,3,3,6,4,4,2,3,2,5,5,4,2,6,8,6,10,3,3,5,3,7,10,4,3,5,5,4,8,7,2,2,3,4,9,6,2,4,5,6,8,6,2,5,6,5,8,7,2,2,2,7,4,6,2,5,3,7,5,5,2,7,4,5,8,6,2,7,5,4,9,7,2,3,7,3,10,2,2,2,5,3,6,4,4,4,5,7,7,3,2,6,6,4,7,3,4,4,5,3,10,8,6,5,8,6,9,3,2,3,5,3,10,8,2,4,5,4,8,6,6,4,7,7,8,5,4,4,5,7,7,6,5,4,5,7,8,6,5,3,7,7,8,8,5,4,8,8,10,6,6,4,8,8,10,5,6,4,8,8,9,6,5,4,8,6,8,8,3,5,5,7,10,6,2,3,3,8,10,6,2,5,2,8,10,3,4,8,9,6,10,2,2,6,8,5,10,8,2,4,3,8,8,6,2,7,3,5,6,5,2,7,8,8,10,8],"worlds":["BLOSSOM GARDEN","JUNGLE TEMPLE","ZEN GARDEN","DESERT OASIS","NORTHERN LIGHTS","PALACE GARDENS"],"lines":["BLOSSOMS ON THE BREEZE AND HAY IN THE BURROW. BUT SOMETHING IS DIGGING UNDER THE LAWN...","VINES, WATERFALLS AND OLD STONE STEPS. THE STONE FEATHERED SERPENT GUARDS THE TEMPLE.","RAKED SAND, RED BRIDGES AND QUIET PONDS. WATCH OUT FOR THE GIANT TANUKI!","HOT SAND, COOL PALMS AND PYRAMIDS ON THE HORIZON. THE SPHINX HAS A RIDDLE READY.","SNOWY PINES UNDER A DANCING SKY. SOMEWHERE IN THE COLD, THE ICE TROLL IS WAITING.","FOUNTAINS, MOSAICS AND GOLDEN DOMES. THE TIGER MAHARAJA RULES HERE."],"bossNames":["GIANT MOLE","FEATHERED SERPENT","GIANT TANUKI","SPHINX","ICE TROLL","TIGER MAHARAJA"],"treasures":["GOLDEN ACORN","SUN MASK","JADE LOTUS","GOLDEN SCARAB","ICE CRYSTAL","JEWEL CROWN"],"critterNames":["SCARAB","FROG","CRAB","SCARAB","ICE BEETLE","JEWEL BEETLE"],"critterTips":["THE SCARAB NEVER LEAVES ITS ROUTE.","THE FROG SITS STILL, THEN HOPS. DON'T STAND NEXT TO IT FOR LONG.","THE CRAB PINCHES FAST. NEVER WAIT NEXT TO IT!","THE SCARAB NEVER LEAVES ITS ROUTE.","NEXT TO AN ICE BEETLE YOU GO NUMB: YOUR NEXT STEP IS SLOW.","THE JEWEL BEETLE LEAVES NO TRAIL: WATCH WHERE IT WALKS."],"critter":[2,0,1,2,3,4],"pigs":[["YZMA","FEARLESS AND CURIOUS. SNIFFS AT EVERYTHING.","TRAIL SNIFFER","VEGETABLES AND TREASURES SPARKLE.",["YZMA PICKS UP THE TRAIL...","YZMA SMELLS SOMETHING TASTY!","YZMA TILTS HER HEAD, CURIOUS.","YZMA SCOUTS THE GARDEN."]],["CHICHA","PLAYFUL AND QUICK. POPCORNS WITH JOY.","POPCORN","THE QUICKEST STEPS OF ALL.",["CHICHA POPCORNS WITH JOY!","CHICHA HAS THE ZOOMIES!","CHICHA DOES A HAPPY SPIN.","CHICHA BOUNCES WITH IMPATIENCE."]],["KRONK","SLY, AND WALKS LIKE THE BOSS.","BOSS PUSH","GROWLS WHEN HE SHOVES A BOULDER.",["KRONK CLAIMS THE GARDEN.","KRONK STARES AT THE BOULDERS...","KRONK WALKS IN LIKE THE BOSS.","KRONK PUFFS HIS CHEST. GRRR."]],["ZOEF","QUIET AND WITHDRAWN. TAKES IT ALL IN.","CALM EYE","MARKS STUCK BOULDERS. 2 MOVES MORE FOR 3 STARS.",["ZOEF RESTS LIKE A LITTLE LOAF.","ZOEF BLINKS SLOWLY. NO HURRY.","ZOEF GIVES A QUIET YAWN.","ZOEF KEEPS TO HIMSELF."]],["PEPPER","SHY BUT LIGHTNING FAST.","QUICK SHADOW","QUICK STEPS, AND THE CLOCK RUNS SLOWER.",["PEPPER STARTLES... AND IS READY.","PEPPER PEEKS AROUND CAREFULLY.","PEPPER DARTS OFF LIKE A SHADOW.","PEPPER FREEZES AND SCANS."]]]};
/*DATA-END*/
const W=128,H=64,FPS=30,BOARD_W=92,HUD_X=93,HUD_W=35,HUD_C=110,MAXW=13,CELLS=143,ANIM=3,FIRE_T=22,LEVEL_COUNT=72,WORLD_COUNT=6,PER_WORLD=12,PIG_COUNT=5,DROP_SETS=8;
const St={Studio:0,Title:1,Menu:2,Levels:3,Pigs:4,Help:5,Credits:6,Card:7,Play:8,Pause:9,Win:10,Rescue:11,Ending:12};
const KUp=1,KDown=2,KLeft=4,KRight=8,KOk=16,KBack=32,KDirs=15;
const BNone=0,BDropping=1,BPlaying=2,BFiring=3,BDown=4;
const TrSteadfast=0,TrHopper=1,TrPincher=2,TrChiller=3,TrTrackless=4;
const ShRow=0,ShColumn=1,ShCross=2,ShBlock=3,ShStripes=4,ShChecker=5,ShDouble=6,ShDiagonals=7,ShScatter=8,ShRing=9,ShCount=10;
/* sounds, lowest priority first: one frame plays the most important one */
const Snd={None:0,Bump:1,Menu:2,Push:3,Growl:4,Eat:5,Drink:6,Chill:7,Goal:8,Back:9,Ok:10,Warn:11,Goals:12,Treasure:13,Drop:14,Fire:15,Slam:16,Hit:17,Defeat:18,BossDown:19,Win:20,Rescue:21};
const SP=D.SP,SP_SMALL=SP.S_BOULDER-SP.L_BOULDER,SP_PIG=SP.YZMA_LA,SP_PIGBIG=SP.YZMA_BIG,SP_BOSS=SP.BOSS_MOLE;
const WORLD_TRAIT=[TrSteadfast,TrHopper,TrPincher,TrSteadfast,TrChiller,TrTrackless];
const HELP=[
 "EAT EVERY VEGETABLE FIRST. A DRINK OF WATER COUNTS TOO. THEN THE GOALS APPEAR: PUSH EVERY BOULDER ONTO A GOAL.",
 "THERE IS NO UNDO. A BOULDER IN A CORNER IS STUCK: BACK = PAUSE, WHERE YOU CAN RESTART. FEW MOVES AND A QUICK RUN GIVE 3 STARS.",
 "CRITTERS WALK THEIR DOTTED ROUTE. TOUCH ONE AND THE LEVEL STARTS AGAIN. A BOULDER ON ITS ROUTE TURNS IT ROUND.",
 "LEVEL 12 IS A BOSS. LOAD EVERY CATAPULT WITH A BOULDER AND STEP ON THE BUTTON. BLINKING TILES GET SLAMMED!"];
const CREDITS=["GUINEA PIG","BOULDER GARDEN","FLIPPER ZERO EDITION","","","A GAME BY","DAVY SCHRO[DER","","","STARRING","@0","@1","@2","@3","@4","","THE WORLDS","#0","#1","#2","#3","#4","#5","","","IN MEMORIAM","","KRONK","ZOEF","","FOREVER IN OUR GARDEN.","","","","MADE WITH","CLAUDE","","THE LEVELS COME FROM","THE PC GAME","","","INVICT GAME STUDIO","DAVYSCHROEDER.NL","","","THANKS FOR PLAYING!"];
const KONAMI=[KUp,KUp,KDown,KDown,KLeft,KRight,KLeft,KRight];
const pad2=n=>(n<10?'0':'')+n;

function sound(g,s){if(s>g.snd)g.snd=s}
/* random numbers: the same ones as the Flipper version */
function rnd(g){g.rng=(Math.imul(g.rng,1664525)+1013904223)>>>0;return g.rng>>>8}
function rndN(g,n){return n>0?rnd(g)%n:0}

/* ---------- drawing: c is 1 dark, 0 lit, 2 the other way round ---------- */
function px(g,x,y,c){if(x<0||y<0||x>=W||y>=H)return;const m=1<<(x&7),i=y*16+(x>>3);if(c===1)g.fb[i]|=m;else if(c===0)g.fb[i]&=~m;else g.fb[i]^=m}
function box(g,x,y,w,h,c){for(let j=0;j<h;j++)for(let i=0;i<w;i++)px(g,x+i,y+j,c)}
function frame(g,x,y,w,h,c){box(g,x,y,w,1,c);box(g,x,y+h-1,w,1,c);box(g,x,y+1,1,h-2,c);box(g,x+w-1,y+1,1,h-2,c)}
function spr(g,id,x,y,flip){const s=D.sprs[id],o=s[0],w=s[1],h=s[2];for(let j=0;j<h;j++)for(let i=0;i<w;i++){const ch=D.px[o+j*w+(flip?w-1-i:i)];if(ch==='X')px(g,x+i,y+j,1);else if(ch==='o')px(g,x+i,y+j,0)}}
/* a picture in one colour: only its dark pixels */
function sprC(g,id,x,y,c){const s=D.sprs[id],o=s[0],w=s[1],h=s[2];for(let j=0;j<h;j++)for(let i=0;i<w;i++)if(D.px[o+j*w+i]==='X')px(g,x+i,y+j,c)}
/* text in the 3x5 font, s times enlarged; '[' is the E with two dots */
function txt(g,t,x,y,s,c){for(let n=0;n<t.length;n++,x+=4*s){const code=t.charCodeAt(n);if(code<32||code>91)continue;const gl=D.font[code-32];for(let k=0;k<15;k++)if(gl&(1<<k))box(g,x+(k%3)*s,y+((k/3)|0)*s,s,s,c)}}
function tw(t,s){const n=t.length;return n?n*4*s-s:0}
function ctxt(g,t,cx,y,s,c){txt(g,t,cx-((tw(t,s)/2)|0),y,s,c)}
/* text in lines of at most n characters, centred on x or starting at x; gives the y under the last line */
function wrap(g,t,x,y,n,c,centre){
 if(n>34)n=34;
 while(t.length){
  let cut=t.length;
  if(cut>n){cut=n;while(cut>0&&t[cut]!==' ')cut--;if(cut===0)cut=n}
  const line=t.slice(0,cut);
  if(centre)ctxt(g,line,x,y,1,c);else txt(g,line,x,y,1,c);
  y+=7;t=t.slice(cut);while(t[0]===' ')t=t.slice(1);
 }
 return y;
}
function bar(g,t,y){box(g,0,y,W,9,1);ctxt(g,t,W/2,y+2,1,0)}

/* ---------- saving ---------- */
function newSave(){return{pig:0,sound:1,zoef:0,pepper:0,tips:0,stars:new Uint8Array(LEVEL_COUNT),best:new Uint16Array(LEVEL_COUNT),relics:0}}
function copySave(s){return{pig:s.pig,sound:s.sound,zoef:s.zoef,pepper:s.pepper,tips:s.tips,stars:s.stars.slice(),best:s.best.slice(),relics:s.relics}}
/* in debug mode nothing is written: it plays on a copy */
function saveWrite(g){if(g.debug||!g.store)return;g.store(g.save)}
function playable(g,lv){return lv<=0||g.debug||g.save.stars[lv-1]>0}
/* the next level to play: the first open one that is not cleared yet */
function frontier(g){let last=0;for(let i=0;i<LEVEL_COUNT;i++){if(!playable(g,i))break;last=i;if(g.save.stars[i]===0)return i}return last}
function pigFree(g,pig){return pig<3||g.debug||!!(pig===3?g.save.zoef:g.save.pepper)}
function countStars(g){let n=0;for(let i=0;i<LEVEL_COUNT;i++)n+=g.save.stars[i];return n}
function countRelics(g){let n=0;for(let i=0;i<LEVEL_COUNT/3;i++)if(g.save.relics&(1<<i))n++;return n}

/* ---------- the level ---------- */
function isWall(g,x,y){if(x<0||y<0||x>=g.lw||y>=g.lh)return true;const c=g.cells[y*MAXW+x];return c==='#'||c===' '}
function boulderAt(g,x,y){for(let i=0;i<g.nb;i++)if(g.bx[i]===x&&g.by[i]===y)return i;return -1}
/* where a cell is on the screen: the outer ring of the map is drawn one pixel thick */
function cellX(g,x){return x<=0?g.ox:g.ox+1+(x-1)*g.T}
function cellY(g,y){return y<=0?g.oy:g.oy+1+(y-1)*g.T}
/* the wall pattern of every world: which pixels of a wall stay lit */
function wallLit(world,x,y){
 switch(world){
  case 0:return((x+2*y)&3)===0;
  case 1:return(y&3)===3||((x+((y>>2)&1)*4)&7)===7;
  case 2:return x%3===2;
  case 3:return y%3===2||((x+(((y/3)|0)&1)*2)&3)===3;
  case 4:return((x+y)&3)===0||((x-y)&3)===0;
  default:return(x&3)===1&&(y&3)===1;
 }
}
function drawWalls(g){
 const world=(g.lv/PER_WORLD)|0;
 g.fb.fill(0);
 for(let y=0;y<g.lh;y++)for(let x=0;x<g.lw;x++){
  if(g.cells[y*MAXW+x]!=='#')continue;
  const ex=x===0||x===g.lw-1,ey=y===0||y===g.lh-1,x0=cellX(g,x),y0=cellY(g,y),w=ex?1:g.T,h=ey?1:g.T;
  for(let j=0;j<h;j++)for(let i=0;i<w;i++)px(g,x0+i,y0+j,(ex||ey||!wallLit(world,x0+i,y0+j))?1:0);
 }
 g.bg.set(g.fb);
}
function say(g,t){g.toast=t;g.toastT=75}
function catLoaded(g){let n=0;for(let i=0;i<g.boss[0];i++)if(boulderAt(g,g.boss[2][i*2],g.boss[2][i*2+1])>=0)n++;return n}

/* --- critters --- */
function critFree(g,x,y,self){
 if(isWall(g,x,y)||boulderAt(g,x,y)>=0)return false;
 for(let i=0;i<g.ncrit;i++){const o=g.crit[i];if(i!==self&&((o.cx===x&&o.cy===y)||(o.step>=0&&o.fx===x&&o.fy===y)))return false}
 return true;
}
/* a boulder can't be pushed onto a critter, or onto the cell it is just leaving */
function critTaken(g,x,y){for(let i=0;i<g.ncrit;i++){const c=g.crit[i];if((c.cx===x&&c.cy===y)||(c.step>=0&&c.fx===x&&c.fy===y))return true}return false}
/* the cell a critter is seen in: its old one until almost halfway through its step */
function critVisible(g,c){const old=c.step>=0&&c.step<g.handover;return[old?c.fx:c.cx,old?c.fy:c.cy]}
function critTouches(g){for(let i=0;i<g.ncrit;i++){const v=critVisible(g,g.crit[i]);if(v[0]===g.px&&v[1]===g.py)return true}return false}
function critChills(g){if(g.trait!==TrChiller)return false;for(let i=0;i<g.ncrit;i++){const v=critVisible(g,g.crit[i]);if(Math.abs(v[0]-g.px)+Math.abs(v[1]-g.py)===1)return true}return false}
function critNext(c,dir){if(c.loop)return((c.index+dir)%c.n+c.n)%c.n;const i=c.index+dir;return i<0||i>=c.n?-1:i}
function critGo(c,x,y){c.fx=c.cx;c.fy=c.cy;c.cx=x;c.cy=y;c.step=0;if(c.cx!==c.fx)c.face=c.cx>c.fx?1:-1}
function critTick(g){
 const lungeAfter=g.trait===TrPincher?6:10,chance=g.trait===TrPincher?75:g.trait===TrSteadfast?0:40;
 for(let i=0;i<g.ncrit;i++){
  const c=g.crit[i];
  if(c.step>=0&&++c.step>=g.stepLen)c.step=-1;
  c.clock--;
  const next=Math.abs(c.cx-g.px)+Math.abs(c.cy-g.py)===1;
  c.nextTo=next&&c.step<0?c.nextTo+1:0;
  if(c.clock>0||c.step>=0)continue;
  if(c.off){ /* back onto its route after a lunge */
   c.clock+=(c.period/2)|0;
   if(critFree(g,c.xy[c.index*2],c.xy[c.index*2+1],i)){critGo(c,c.xy[c.index*2],c.xy[c.index*2+1]);c.off=0}
  }else if(chance>0&&c.nextTo>=lungeAfter&&rndN(g,100)<chance&&critFree(g,g.px,g.py,i)){
   /* the lunge: one quick step onto the guinea pig's cell */
   c.clock+=(c.period*6/10)|0;critGo(c,g.px,g.py);c.off=1;c.nextTo=0;
  }else{
   c.clock+=c.period;
   let ni=critNext(c,c.dir);
   if(ni<0||!critFree(g,c.xy[ni*2],c.xy[ni*2+1],i)){
    /* the end of its lane, or a boulder or another critter in the way: turn round */
    c.dir=-c.dir;ni=critNext(c,c.dir);
    if(ni>=0&&!critFree(g,c.xy[ni*2],c.xy[ni*2+1],i))ni=-1;
   }
   if(ni>=0){c.index=ni;critGo(c,c.xy[ni*2],c.xy[ni*2+1])}
  }
 }
}

/* --- the boss: [ncat, captive, catapults, button, drops, moves] --- */
function bossStartPhase(g,restart){
 g.slam.fill(0);g.bwarn=g.bflash=g.bchain=0;g.bchainNow=false;
 if(!restart){g.bphaseMoves=g.moves;g.bphasePushes=g.pushes}
 g.moves=g.bphaseMoves;g.pushes=g.bphasePushes;
 g.nb=0;g.px=g.boss[3][0];g.py=g.boss[3][1];g.anim=0;g.queued=0;g.bhint=g.bnag=false;g.bstage=BDropping;g.btimer=0;
}
/* a new fight: full health, round 1, and new places for the boulders */
function bossReset(g){
 g.bphase=0;g.bhp=3;g.bhit=0;g.moves=g.pushes=0;g.par=0;
 for(let i=0;i<3;i++){g.bset[i]=rndN(g,DROP_SETS);g.par+=g.boss[5][i][g.bset[i]]}
 bossStartPhase(g,false);
}
function bossDropSet(g){return g.boss[4][g.bphase]+g.bset[g.bphase]*g.boss[0]*2}
/* frames between two strikes (which 0) or of the warning before one (which 1): later worlds and a hurt boss are faster */
function bossPace(g,which){const f=[425,489,562,646,646,855],den=f[(g.lv/PER_WORLD)|0]*(2+(3-g.bhp)),num=which?108000:44400;return((num+((den/2)|0))/den)|0}
function slamAdd(g,x,y){if(!isWall(g,x,y))g.slam[y*MAXW+x]=1}
function slamLine(g,row,index){if(index<0||index>=(row?g.lh:g.lw))return;const n=row?g.lw:g.lh;for(let i=0;i<n;i++)slamAdd(g,row?i:index,row?index:i)}
function slamShape(g,shape){
 const w=(g.lv/PER_WORLD)|0,x=g.px,y=g.py;
 switch(shape){
  case ShRow:slamLine(g,true,y);break;
  case ShColumn:slamLine(g,false,x);break;
  case ShCross:slamLine(g,true,y);slamLine(g,false,x);break;
  case ShBlock:{const hw=w>=3?2:1;for(let dy=-1;dy<=1;dy++)for(let dx=-hw;dx<=hw;dx++)slamAdd(g,x+dx,y+dy);break}
  case ShStripes:{const rows=w===0||rndN(g,100)<50,n=rows?g.lh:g.lw,mine=rows?y:x;for(let i=0;i<n;i++)if(((i-mine)&1)===0)slamLine(g,rows,i);break}
  case ShChecker:for(let j=0;j<g.lh;j++)for(let i=0;i<g.lw;i++)if(((i+j-x-y)&1)===0)slamAdd(g,i,j);break;
  case ShDouble:{const rows=rndN(g,100)<50,mine=rows?y:x,other=mine+(rndN(g,100)<50?2:-2);slamLine(g,rows,mine);slamLine(g,rows,other);break}
  case ShDiagonals:for(let k=-MAXW;k<=MAXW;k++){slamAdd(g,x+k,y+k);slamAdd(g,x+k,y-k)}break;
  case ShScatter:for(let j=0;j<g.lh;j++)for(let i=0;i<g.lw;i++)if(rndN(g,100)<35)slamAdd(g,i,j);slamAdd(g,x,y);break;
  default:for(let dy=-2;dy<=2;dy++)for(let dx=-2;dx<=2;dx++)if(dx||dy)slamAdd(g,x+dx,y+dy);say(g,"STAND STILL!");break;
 }
}
/* a safe cell must be within two steps: otherwise a cell next to the guinea pig is spared */
function slamEscape(g){
 const dx=[0,0,-1,1],dy=[-1,1,0,0];
 if(!g.slam[g.py*MAXW+g.px])return;
 const seen=new Uint8Array(CELLS),ring=[];let front=[g.py*MAXW+g.px];
 seen[front[0]]=1;
 for(let depth=0;depth<2;depth++){
  const next=[];
  for(let f=0;f<front.length;f++)for(let d=0;d<4;d++){
   const x=front[f]%MAXW+dx[d],y=((front[f]/MAXW)|0)+dy[d];
   if(isWall(g,x,y)||seen[y*MAXW+x]||boulderAt(g,x,y)>=0)continue;
   seen[y*MAXW+x]=1;
   if(!g.slam[y*MAXW+x])return;
   if(next.length<16)next.push(y*MAXW+x);
   if(depth===0)ring.push(y*MAXW+x);
  }
  front=next;
 }
 if(ring.length>0)g.slam[ring[rndN(g,ring.length)]]=0;else g.slam[g.py*MAXW+g.px]=0;
}
function slamPick(g){
 const w=(g.lv/PER_WORLD)|0,lost=3-g.bhp,chained=g.bchainNow;
 g.bchainNow=false;g.slam.fill(0);
 if(lost===0){ /* full health: a line, often the one the guinea pig is on */
  const row=w===0||rndN(g,100)<50,index=rndN(g,100)<55?(row?g.py:g.px):1+rndN(g,(row?g.lh:g.lw)-2);
  slamLine(g,row,index);
  if(w>=3&&rndN(g,100)<30)slamLine(g,row,index+(rndN(g,100)<50?2:-2));
  return;
 }
 let pool=[];
 for(let s=0;s<ShCount;s++){
  if(s===g.blast)continue;
  if(s<=ShStripes||(s<=ShDouble&&w>=1)||(s<=ShScatter&&s>ShDouble&&w>=2)||(s===ShRing&&w>=3))pool.push(s);
 }
 const shape=pool[rndN(g,pool.length)];
 g.blast=shape;slamShape(g,shape);
 const last=g.bhp<=1,combo=w<2?0:last?20+10*(w-2):(w>=4?15:0);
 if(shape!==ShRing&&rndN(g,100)<combo){ /* later worlds: two patterns at once */
  pool=pool.filter(s=>s!==shape&&s!==ShRing&&s!==ShChecker&&s!==ShScatter);
  if(pool.length>0)slamShape(g,pool[rndN(g,pool.length)]);
 }
 slamEscape(g);
 if(w>=4&&!chained&&g.bchain===0&&rndN(g,100)<(last?25+15*(w-4):15))g.bchain=1;
}
function defeat(g){if(g.defeatT>0||g.winT>0)return;g.defeatT=FPS;g.queued=0;sound(g,Snd.Defeat)}
function bossSlam(g){
 if(g.bwarn>0){
  if(--g.bwarn===0){ /* the strike */
   const hit=g.slam[g.py*MAXW+g.px]!==0;
   g.bflash=4;g.shake=8;sound(g,Snd.Slam);
   g.bnext=g.bclock+((bossPace(g,0)*(80+rndN(g,41))/100)|0);
   if(g.bchain>0){g.bchain--;g.bchainNow=true;g.bnext=g.bclock+4}
   if(hit)defeat(g);
  }else if(g.bwarn%15===0)sound(g,Snd.Warn);
  return;
 }
 if(g.bclock<g.bnext)return;
 slamPick(g);
 g.slam[g.boss[3][1]*MAXW+g.boss[3][0]]=0; /* the button is always safe */
 let any=false;for(let i=0;i<CELLS;i++)if(g.slam[i])any=true;
 if(!any){g.bnext=g.bclock+FPS;return}
 g.bwarn=bossPace(g,1);sound(g,Snd.Warn);
}
function bossTick(g){
 g.btimer++;
 if(g.bhit>0)g.bhit--;
 if(g.bflash>0&&--g.bflash===0)g.slam.fill(0);
 switch(g.bstage){
  case BDropping:
   if(g.btimer===21){ /* the boulders land */
    const d=bossDropSet(g);g.nb=g.boss[0];
    for(let i=0;i<g.nb;i++){g.bx[i]=D.drops[d+i*2];g.by[i]=D.drops[d+i*2+1]}
    g.shake=5;sound(g,Snd.Drop);
   }
   if(g.btimer>=27){g.bstage=BPlaying;g.bnext=g.bclock+((bossPace(g,0)*(75+rndN(g,26))/100)|0)}
   break;
  case BPlaying:
   g.bclock++;bossSlam(g);
   if(!g.bhint&&catLoaded(g)===g.boss[0]){g.bhint=true;say(g,"ALL LOADED: STEP ON THE BUTTON!")}
   break;
  case BFiring:
   if(g.btimer===FIRE_T){ /* the volley hits */
    g.bhp--;g.bhit=12;g.shake=6;
    if(g.bhp<=0){g.bstage=BDown;g.btimer=0;sound(g,Snd.BossDown);break}
    sound(g,Snd.Hit);g.bphase++;g.bphaseMoves=g.moves;g.bphasePushes=g.pushes;
    say(g,g.bhp===1?"LAST LIFE: THE BOSS IS FURIOUS!":"HIT! THE BOSS GETS ANGRY!");
   }
   if(g.btimer>=FIRE_T+39)bossStartPhase(g,false);
   break;
  case BDown:
   if(g.btimer>=78){g.bstage=BNone;win(g)}
   break;
 }
}
/* after every step in a boss level: on the button with every catapult loaded, they fire */
function bossMoved(g){
 if(g.bstage!==BPlaying)return;
 if(g.px!==g.boss[3][0]||g.py!==g.boss[3][1]){g.bnag=false;return}
 const loaded=catLoaded(g);
 if(loaded===g.boss[0]){
  g.bstage=BFiring;g.btimer=0;g.bwarn=g.bflash=0;g.slam.fill(0);
  for(let i=0;i<g.boss[0];i++){const b=boulderAt(g,g.boss[2][i*2],g.boss[2][i*2+1]);if(b>=0){g.nb--;g.bx[b]=g.bx[g.nb];g.by[b]=g.by[g.nb]}}
  sound(g,Snd.Fire);
 }else if(!g.bnag){g.bnag=true;g.toast="LOAD EVERY CATAPULT FIRST! "+loaded+"/"+g.boss[0];g.toastT=75}
}

/* --- loading a level: [w, h, par, seconds, critters, first critter, boss, map] --- */
function levelLoad(g,lv){
 const d=D.levels[lv],world=(lv/PER_WORLD)|0,w=d[0],h=d[1];
 g.lv=lv;g.lw=w;g.lh=h;
 g.T=(62/(h-2))|0;
 if((((BOARD_W-2)/(w-2))|0)<g.T)g.T=((BOARD_W-2)/(w-2))|0;
 if(g.T>8)g.T=8;
 g.small=g.T<8;
 g.ox=((BOARD_W-((w-2)*g.T+2))/2)|0;g.oy=((H-((h-2)*g.T+2))/2)|0;
 g.nb=g.vegLeft=0;g.hasRelic=g.gotRelic=false;
 g.cells.fill(' ');g.items.fill('');
 for(let y=0;y<h;y++)for(let x=0;x<w;x++){
  const ch=D.maps[d[7]+y*w+x],i=y*MAXW+x;
  g.cells[i]=(ch==='#'||ch===' '||ch==='G'||ch==='K'||ch==='T')?ch:'.';
  if(ch==='c'||ch==='v'||ch==='r'||ch==='w'){g.items[i]=ch;g.vegLeft++}
  else if(ch==='R'){g.items[i]=ch;g.hasRelic=true}
  else if(ch==='P'){g.px=x;g.py=y}
  else if(ch==='B'&&g.nb<6){g.bx[g.nb]=x;g.by[g.nb]=y;g.nb++}
 }
 g.face=1;g.anim=g.moves=g.pushes=g.chill=g.defeatT=g.winT=g.toastT=g.shake=g.goalsT=0;g.animB=-1;g.clock=0;g.dirKey=g.queued=0;
 g.par=d[2];g.timed=d[6]===255&&!(lv===0&&g.save.stars[0]===0);
 /* the critters */
 g.trait=WORLD_TRAIT[world];g.stepLen=g.trait===TrHopper?9:16;g.handover=g.trait===TrHopper?4:7;
 g.ncrit=d[4];g.crit=[];
 for(let i=0;i<g.ncrit;i++){
  const p=D.patrols[d[5]+i];
  g.crit.push({n:p[0],loop:p[1],period:p[2],xy:p[3],index:0,dir:1,step:-1,off:0,nextTo:0,cx:p[3][0],cy:p[3][1],fx:p[3][0],fy:p[3][1],
   face:p[3][2]<p[3][0]?-1:1,clock:(p[2]*(35+30*i)/100)|0});
 }
 /* the boss */
 g.boss=d[6]===255?null:D.bosses[d[6]];
 g.bstage=BNone;g.bclock=g.bnext=g.bwarn=g.bflash=g.bhit=0;g.blast=ShRow;g.slam.fill(0);
 drawWalls(g);
 if(g.boss)bossReset(g);
}
/* round half to even, as the PC game rounds */
function rhe(num,den){let q=(num/den)|0;const r=num%den;if(r*2>den||(r*2===den&&(q&1)))q++;return q}
/* the stars a run is worth right now: by moves and, in a timed level, by time (the lower of the two) */
function starsNow(g){
 const extra=g.save.pig===3?2:0,three=g.par+4+rhe(g.par,10)+extra,two=g.par+12+rhe(g.par,4)+extra;
 let s=g.moves<=three?3:g.moves<=two?2:1;
 if(g.timed){const t3=D.levels[g.lv][3],t2=(((t3*3+20+4)/5)|0)*5,byTime=g.clock<=t3*600?3:g.clock<=t2*600?2:1;if(byTime<s)s=byTime}
 return s;
}
function levelComplete(g){
 if(g.boss||g.vegLeft>0)return false;
 let goals=0;
 for(let y=0;y<g.lh;y++)for(let x=0;x<g.lw;x++)if(g.cells[y*MAXW+x]==='G'){goals++;if(boulderAt(g,x,y)<0)return false}
 return goals>0;
}
function win(g){g.winT=24;g.queued=0;g.starsWon=starsNow(g);sound(g,Snd.Win)}
/* the result goes into the save: stars, fewest moves, the treasure, a freed friend */
function winStore(g){
 const s=g.save,lv=g.lv;
 g.newBest=s.stars[lv]>0&&g.moves<s.best[lv];
 if(s.stars[lv]===0||g.moves<s.best[lv])s.best[lv]=g.moves;
 if(g.starsWon>s.stars[lv])s.stars[lv]=g.starsWon;
 g.newRelic=g.gotRelic&&!(s.relics&(1<<((lv/3)|0)));
 if(g.gotRelic)s.relics|=1<<((lv/3)|0);
 g.card=0;
 if(g.boss&&g.boss[1]===1&&!s.zoef){s.zoef=1;g.card=3}
 if(g.boss&&g.boss[1]===2&&!s.pepper){s.pepper=1;g.card=4}
 saveWrite(g);
}
function step(g,dx,dy){
 const tx=g.px+dx,ty=g.py+dy;
 if(dx)g.face=dx;
 if(isWall(g,tx,ty))return false;
 const b=boulderAt(g,tx,ty);
 if(b>=0){
  const nx=tx+dx,ny=ty+dy;
  if(isWall(g,nx,ny)||g.cells[ny*MAXW+nx]==='T'||boulderAt(g,nx,ny)>=0||critTaken(g,nx,ny)){sound(g,Snd.Bump);return false}
  g.bx[b]=nx;g.by[b]=ny;g.pushes++;
  sound(g,g.save.pig===2?Snd.Growl:Snd.Push);
  if(g.cells[ny*MAXW+nx]==='G'&&g.vegLeft===0)sound(g,Snd.Goal);
 }
 g.px=tx;g.py=ty;g.moves++;g.anim=ANIM;g.animDx=dx;g.animDy=dy;g.animB=b;
 const it=g.items[ty*MAXW+tx];
 if(it){
  g.items[ty*MAXW+tx]='';
  if(it==='R'){g.gotRelic=true;sound(g,Snd.Treasure);g.toast=D.treasures[(g.lv/PER_WORLD)|0]+"!";g.toastT=45}
  else{sound(g,it==='w'?Snd.Drink:Snd.Eat);if(--g.vegLeft===0){sound(g,Snd.Goals);g.goalsT=36}}
 }
 if(g.boss)bossMoved(g);else if(levelComplete(g))win(g);
 if(critTouches(g))defeat(g);else if(critChills(g)){g.chill=FPS/2;sound(g,Snd.Chill)}
 return true;
}
function go(g,key){step(g,key===KLeft?-1:key===KRight?1:0,key===KUp?-1:key===KDown?1:0)}

/* ---------- the screens ---------- */
function setState(g,st){g.st=st;g.tick=0;g.sel=0;g.page=0;g.shake=0}
/* a level starts with its cards: the world (before its first level), then the level or the boss */
function startLevel(g,lv){levelLoad(g,lv);setState(g,St.Card);g.card=lv%PER_WORLD===0?0:1}
/* the tip on the level card, if this level brings something new */
function cardTip(g){
 const world=(g.lv/PER_WORLD)|0;
 if(g.lv===0&&g.save.stars[0]===0)return"EAT ALL THE VEGETABLES. THEN THE GOAL APPEARS: PUSH THE BOULDER ONTO IT.";
 if(g.ncrit>0&&!g.boss){
  if(!(g.save.tips&64))return"CRITTERS WALK THEIR DOTTED ROUTE. TOUCH ONE AND THE LEVEL STARTS AGAIN!";
  if(!(g.save.tips&(1<<world)))return D.critterTips[world];
 }
 return null;
}
function cardDone(g){
 if(g.card===0){g.card=1;g.tick=0;return}
 if(g.ncrit>0&&!g.boss){const world=(g.lv/PER_WORLD)|0;if(!(g.save.tips&64))g.save.tips|=64;else g.save.tips|=1<<world}
 setState(g,St.Play);
}
function toggleSound(g){g.save.sound=g.save.sound?0:1;saveWrite(g)}
function toggleDebug(g){
 if(!g.debug){g.kept=copySave(g.save);g.debug=true}
 else{const snd=g.save.sound;g.save=g.kept;g.save.sound=snd;g.debug=false}
 sound(g,Snd.Treasure);
}
function updatePlay(g,hit){
 if(g.toastT>0)g.toastT--;
 if(g.shake>0)g.shake--;
 if(g.defeatT>0){ /* caught: a moment later the level (or the whole boss fight) starts again */
  if(--g.defeatT===0){levelLoad(g,g.lv);say(g,g.boss?"BOSS BACK AT FULL STRENGTH!":"CAUGHT! TRY AGAIN.")}
  return;
 }
 if(g.winT>0){if(--g.winT===0){winStore(g);setState(g,St.Win)}return}
 if(hit&KBack){setState(g,St.Pause);sound(g,Snd.Back);return}
 if(g.anim>0)g.anim--;
 if(g.chill>0)g.chill--;
 if(g.goalsT>0)g.goalsT--;
 if(g.moves>0||g.boss)g.clock+=g.save.pig===4?17:20; /* Pepper's clock runs slower */
 const blocked=g.bstage===BDropping||g.bstage===BFiring||g.bstage===BDown;
 /* the newest arrow that is still held walks on; a tap during a step is kept for the next one */
 const dirs=hit&KDirs;
 if(dirs){const key=dirs&KLeft?KLeft:dirs&KRight?KRight:dirs&KUp?KUp:KDown;g.dirKey=key;g.queued=key;g.repeatT=g.save.pig===1||g.save.pig===4?6:8}
 if(!(g.keysDown&g.dirKey))g.dirKey=0;
 if(blocked)g.queued=0;
 else if(g.anim===0&&g.chill===0){
  if(g.queued){go(g,g.queued);g.queued=0}
  else if(g.dirKey&&--g.repeatT<=0){go(g,g.dirKey);g.repeatT=g.save.pig===1||g.save.pig===4?4:g.save.pig===3?6:5}
 }
 if(g.defeatT>0||g.winT>0)return;
 if(g.bstage!==BDown){critTick(g);if(critTouches(g))defeat(g)}
 if(g.boss&&g.defeatT===0)bossTick(g);
}
function menuMove(g,hit,n){if(hit&KUp)g.sel=(g.sel+n-1)%n;if(hit&KDown)g.sel=(g.sel+1)%n;if(hit&(KUp|KDown))sound(g,Snd.Menu)}
function firstFreeWorld(g,world,dir){for(let w=world+dir;w>=0&&w<WORLD_COUNT;w+=dir)if(playable(g,w*PER_WORLD))return w;return world}
function update(g,hit){
 switch(g.st){
  case St.Studio:if(g.tick>80||(hit&&g.tick>5))setState(g,St.Title);break;
  case St.Title:
   if(hit&KDirs){ /* the secret keys for debug mode */
    const key=hit&KUp?KUp:hit&KDown?KDown:hit&KLeft?KLeft:KRight;
    g.konami=key===KONAMI[g.konami]?g.konami+1:key===KONAMI[0]?1:0;
    if(g.konami===8){g.konami=0;toggleDebug(g)}
   }
   if(hit&KOk){setState(g,St.Menu);sound(g,Snd.Ok)}else if(hit&KBack)g.quit=true;
   break;
  case St.Menu:
   menuMove(g,hit,6);
   if(hit&KBack){setState(g,St.Title);sound(g,Snd.Back)}
   else if(hit&KOk){
    const sel=g.sel;sound(g,Snd.Ok);
    if(sel===0)startLevel(g,frontier(g));
    else if(sel===1){setState(g,St.Levels);g.sel=frontier(g)}
    else if(sel===2){setState(g,St.Pigs);g.sel=g.save.pig}
    else if(sel===3)setState(g,St.Help);
    else if(sel===4)toggleSound(g);
    else setState(g,St.Credits);
   }
   break;
  case St.Levels:{
   const world=(g.sel/PER_WORLD)|0,i=g.sel%PER_WORLD;let to=g.sel;
   if(hit&KLeft){if(i%6>0)to=g.sel-1;else if(firstFreeWorld(g,world,-1)!==world)to=firstFreeWorld(g,world,-1)*PER_WORLD+i+5}
   if(hit&KRight){if(i%6<5)to=g.sel+1;else if(firstFreeWorld(g,world,1)!==world)to=firstFreeWorld(g,world,1)*PER_WORLD+i-5}
   if(hit&(KUp|KDown))to=world*PER_WORLD+(i+6)%PER_WORLD;
   if(to!==g.sel){g.sel=to;sound(g,Snd.Menu)}
   if(hit&KBack){setState(g,St.Menu);g.sel=1;sound(g,Snd.Back)}
   else if(hit&KOk){if(playable(g,g.sel)){sound(g,Snd.Ok);startLevel(g,g.sel)}else sound(g,Snd.Bump)}
   break}
  case St.Pigs:
   if(hit&(KLeft|KRight)){const dir=hit&KLeft?PIG_COUNT-1:1;do g.sel=(g.sel+dir)%PIG_COUNT;while(!pigFree(g,g.sel));sound(g,Snd.Menu)}
   if(hit&KOk){g.save.pig=g.sel;saveWrite(g);sound(g,Snd.Ok)}
   if(hit&(KOk|KBack)){if(!(hit&KOk))sound(g,Snd.Back);setState(g,St.Menu);g.sel=2}
   break;
  case St.Help:
   if((hit&(KRight|KOk))&&g.page<3){g.page++;sound(g,Snd.Menu)}
   else if((hit&KLeft)&&g.page>0){g.page--;sound(g,Snd.Menu)}
   else if(hit&(KBack|KOk)){setState(g,St.Menu);g.sel=3;sound(g,Snd.Back)}
   break;
  case St.Credits:
   if(g.keysDown&KOk)g.tick+=3; /* hold OK to go faster */
   if((hit&KBack)||g.tick>(CREDITS.length*9+H+20)*3){setState(g,St.Menu);g.sel=5}
   break;
  case St.Card:if((hit&&g.tick>6)||(g.card===1&&!g.boss&&!cardTip(g)&&g.tick>50))cardDone(g);break;
  case St.Play:updatePlay(g,hit);break;
  case St.Pause:
   menuMove(g,hit,5);
   if(hit&KBack){setState(g,St.Play);sound(g,Snd.Back)}
   else if(hit&KOk){
    const sel=g.sel;sound(g,Snd.Ok);
    if(sel===0)setState(g,St.Play);
    else if(sel===1){ /* restart: the level, or in a boss fight this round */
     if(g.boss&&g.bstage!==BDown&&g.bstage!==BNone)bossStartPhase(g,true);else if(!g.boss)levelLoad(g,g.lv);
     setState(g,St.Play);
    }else if(sel===2){const lv=g.lv;setState(g,St.Levels);g.sel=lv}
    else if(sel===3){toggleSound(g);g.sel=3}
    else setState(g,St.Menu);
   }
   break;
  case St.Win:
   if(g.tick<12)break;
   if(hit&KOk){
    sound(g,Snd.Ok);
    if(g.card>=3){setState(g,St.Rescue);sound(g,Snd.Rescue)}
    else if(g.lv===LEVEL_COUNT-1)setState(g,St.Ending);
    else startLevel(g,g.lv+1);
   }else if(hit&KBack){const lv=g.lv;setState(g,St.Levels);g.sel=lv;sound(g,Snd.Back)}
   break;
  case St.Rescue:if((hit&KOk)&&g.tick>45){sound(g,Snd.Ok);startLevel(g,g.lv+1)}break;
  case St.Ending:if((hit&KOk)&&g.tick>30)setState(g,St.Credits);break;
 }
}

/* ---------- drawing the screens ---------- */
function drawStars(g,x,y,n,big){for(let i=0;i<3;i++)spr(g,(big?SP.STAR:SP.MINISTAR)+(i<n?0:1),x+i*(big?11:6),y,false)}
function timeText(clock){const sec=(clock/600)|0;return((sec/60)|0)+":"+pad2(sec%60)}
function piece(g,id){return id+(g.small?SP_SMALL:0)}
/* a boulder that is still sliding into its cell */
function sliding(g,b){return b>=0&&b===g.animB&&g.anim>0}
function drawBoard(g){
 const T=g.T,world=(g.lv/PER_WORLD)|0;
 g.fb.set(g.bg);
 /* the routes of the critters: a dot on every cell (the jewel beetle leaves none) */
 if(g.trait!==TrTrackless)for(let i=0;i<g.ncrit;i++)for(let k=0;k<g.crit[i].n;k++){
  const x=g.crit[i].xy[k*2],y=g.crit[i].xy[k*2+1];
  box(g,cellX(g,x)+((T/2)|0)-1,cellY(g,y)+((T/2)|0)-1,2,2,1);
 }
 for(let y=1;y<g.lh-1;y++)for(let x=1;x<g.lw-1;x++){
  const i=y*MAXW+x,x0=cellX(g,x),y0=cellY(g,y),c=g.cells[i],it=g.items[i];
  if(c==='G'&&g.vegLeft===0&&!(g.goalsT&4))spr(g,piece(g,SP.L_GOAL),x0,y0,false);
  if(c==='K'){const b=boulderAt(g,x,y);spr(g,piece(g,b>=0&&!sliding(g,b)?SP.L_CAT_ON:SP.L_CAT),x0,y0,false)}
  if(c==='T'){
   spr(g,piece(g,SP.L_BUTTON),x0,y0,false);
   if(g.boss&&g.bstage===BPlaying&&catLoaded(g)===g.boss[0]&&(g.tick&4))box(g,x0,y0,T,T,2);
  }
  if(it){
   const id=it==='c'?SP.L_CARROT:it==='v'?SP.L_LETTUCE:it==='r'?SP.L_PEPPER:it==='w'?SP.L_WATER:SP.L_GEM;
   spr(g,piece(g,id),x0,y0,false);
   /* Yzma's nose: vegetables and treasures sparkle */
   if(g.save.pig===0&&(g.tick+i*7)%40<4){px(g,x0+T-2,y0,2);px(g,x0+T-1,y0+1,2);px(g,x0+T-3,y0+1,2);px(g,x0+T-2,y0+2,2)}
   else if(it==='R'&&(g.tick&16))px(g,x0+((T/2)|0),y0+((T/2)|0)-1,2);
  }
 }
 /* shadows where the boss's boulders are about to land */
 if(g.bstage===BDropping&&g.btimer<21&&(g.btimer&2)){
  const d=bossDropSet(g);
  for(let i=0;i<g.boss[0];i++)spr(g,piece(g,SP.L_SHADOW),cellX(g,D.drops[d+i*2]),cellY(g,D.drops[d+i*2+1]),false);
 }
 const slide=(g.anim*T/ANIM)|0;
 for(let i=0;i<g.nb;i++){
  const x=g.bx[i],y=g.by[i],c=g.cells[y*MAXW+x];let x0=cellX(g,x),y0=cellY(g,y);
  if(sliding(g,i)){x0-=g.animDx*slide;y0-=g.animDy*slide}
  else if(c==='K')continue; /* drawn as a loaded catapult */
  spr(g,piece(g,c==='G'&&g.vegLeft===0?SP.L_BOULDER_GOAL:SP.L_BOULDER),x0,y0,false);
  /* Zoef's calm eye: a boulder stuck in a corner, away from a goal, gets a mark */
  if(g.save.pig===3&&!g.boss&&c!=='G'&&(isWall(g,x-1,y)||isWall(g,x+1,y))&&(isWall(g,x,y-1)||isWall(g,x,y+1))&&g.anim===0)
   box(g,x0+((T/2)|0)-1,y0+((T/2)|0)-1,2,2,0);
 }
 for(let i=0;i<g.ncrit;i++){
  const c=g.crit[i];let x0=cellX(g,c.cx),y0=cellY(g,c.cy);
  if(c.step>=0){
   const left=((g.stepLen-c.step)*T/g.stepLen)|0;
   x0-=(c.cx-c.fx)*left;y0-=(c.cy-c.fy)*left;
   if(g.trait===TrHopper)y0-=c.step<((g.stepLen/2)|0)?2:1; /* the frog hops */
  }
  spr(g,piece(g,SP.L_FROG+D.critter[world]),x0,y0,(c.face<0)!==(c.step>=0&&!!(c.step&4)));
 }
 { /* the guinea pig */
  const x0=cellX(g,g.px)-g.animDx*(g.anim>0?slide:0);let y0=cellY(g,g.py)-g.animDy*(g.anim>0?slide:0);
  const id=SP_PIG+g.save.pig*4+(g.small?2:0)+((g.moves&1)?1:0);
  if(g.winT>0&&(g.winT&4))y0-=2; /* a happy hop */
  if(g.defeatT===0||(g.defeatT&2))spr(g,id,x0,y0,g.face<0);
  if(g.chill>0)spr(g,SP.SNOW,x0+(((T-5)/2)|0),y0-6<0?y0+T:y0-6,false);
 }
 /* the tiles the boss is about to slam blink; at the strike they flash */
 if(g.bwarn>0||g.bflash>0)for(let y=1;y<g.lh-1;y++)for(let x=1;x<g.lw-1;x++){
  if(!g.slam[y*MAXW+x])continue;
  const x0=cellX(g,x),y0=cellY(g,y);
  if(g.bflash>0)box(g,x0,y0,T,T,2);
  else if(g.bwarn>30?(g.tick&8):(g.tick&2)){for(let j=0;j<T;j++)for(let i=(j&1);i<T;i+=2)px(g,x0+i,y0+j,2)}
  else frame(g,x0,y0,T,T,2);
 }
}
function drawHud(g){
 const world=(g.lv/PER_WORLD)|0;
 box(g,HUD_X,0,HUD_W,H,0);box(g,HUD_X,0,HUD_W,9,1);
 ctxt(g,(world+1)+"-"+pad2(g.lv%PER_WORLD+1),HUD_C+1,2,1,0);
 if(g.boss){
  const ox=g.bhit>0?(g.tick&2)-1:0,sink=g.bstage===BDown?(g.btimer/4)|0:0;
  if(sink<22){spr(g,SP_BOSS+world,HUD_C-13+ox,11+sink,false);box(g,HUD_X,33,HUD_W,22,0)}
  if(g.bhit>0&&(g.bhit&2))box(g,HUD_C-14,10,30,23,2);
  for(let i=0;i<3;i++)spr(g,i<g.bhp?SP.HEART:SP.HEART0,HUD_C-10+i*7,35,false);
  ctxt(g,"LOAD "+(g.bstage===BFiring||g.bstage===BDown?0:catLoaded(g))+"/"+g.boss[0],HUD_C+1,43,1,1);
  ctxt(g,"MOVES",HUD_C+1,51,1,1);
  ctxt(g,""+g.moves,HUD_C+1,58,1,1);
  return;
 }
 /* what is left to eat, or how many boulders are home */
 if(g.vegLeft>0){spr(g,SP.L_CARROT,HUD_X+6,11,false);txt(g,"X"+g.vegLeft,HUD_X+17,13,1,1)}
 else{
  let goals=0,home=0;
  for(let i=0;i<g.lh*MAXW;i++)if(g.cells[i]==='G'){goals++;if(boulderAt(g,i%MAXW,(i/MAXW)|0)>=0)home++}
  spr(g,SP.L_BOULDER_GOAL,HUD_X+4,11,false);txt(g,home+"/"+goals,HUD_X+15,13,1,1);
 }
 ctxt(g,"MOVES",HUD_C+1,22,1,1);
 ctxt(g,""+g.moves,HUD_C+1,29,2,1);
 if(g.timed){ctxt(g,"TIME",HUD_C+1,42,1,1);ctxt(g,timeText(g.clock),HUD_C+1,48,1,1)}
 drawStars(g,HUD_C-8,57,starsNow(g),false);
}
/* the boss's boulders on their way from the catapults to the boss */
function drawFlights(g){
 if(g.bstage!==BFiring||g.btimer>=FIRE_T)return;
 for(let i=0;i<g.boss[0];i++){
  const x1=cellX(g,g.boss[2][i*2]),y1=cellY(g,g.boss[2][i*2+1]),t=g.btimer;
  const x=x1+(((HUD_C-4-x1)*t/FIRE_T)|0),y=y1+(((16-y1)*t/FIRE_T)|0)-(((t*(FIRE_T-t))/12)|0);
  spr(g,piece(g,SP.L_BOULDER),x,y,false);
 }
}
function drawToast(g){if(g.toastT<=0)return;bar(g,g.toast,cellY(g,g.py)>36?0:H-9)}
function drawDebug(g){if(!g.debug)return;box(g,0,0,21,7,0);txt(g,"DEBUG",1,1,1,1)}
function drawLevelCard(g){
 const world=(g.lv/PER_WORLD)|0,stage=g.lv%PER_WORLD+1;
 if(g.card===0){ /* the world */
  bar(g,"WORLD "+(world+1),0);
  ctxt(g,D.worlds[world],W/2,13,2,1);
  wrap(g,D.lines[world],W/2,28,31,1,true);
  if(g.tick&16)ctxt(g,"OK",W/2,58,1,1);
  return;
 }
 if(g.boss){
  bar(g,"WORLD "+(world+1)+" - BOSS",0);
  spr(g,SP_BOSS+world,3,11,false);
  const y=wrap(g,D.bossNames[world],35,12,22,1,false);
  if(g.boss[1])wrap(g,D.pigs[g.boss[1]+2][0]+" IS LOCKED IN A CAGE!",35,y+2,22,1,false);
  wrap(g,"LOAD EVERY CATAPULT WITH A BOULDER, THEN STEP ON THE BUTTON. BLINKING TILES GET SLAMMED!",1,36,31,1,false);
  if(g.tick&16)txt(g,"OK",W-9,58,1,1);
  return;
 }
 bar(g,D.worlds[world]+" "+(world+1)+"-"+pad2(stage),0);
 const tip=cardTip(g),pig=g.save.pig,hop=(g.tick%20)<4?1:0;
 spr(g,SP_PIGBIG+pig,49,(tip?12:18)-hop,false);
 ctxt(g,D.pigs[pig][4][(g.lv*7+pig)%4],W/2,tip?31:40,1,1);
 if(tip){box(g,0,38,W,1,1);wrap(g,tip,W/2,42,31,1,true)}
}
function drawTitle(g){
 ctxt(g,"GUINEA PIG",W/2,2,2,1);
 ctxt(g,"BOULDER GARDEN",W/2,15,2,1);
 const bob=(g.tick%30)<4?1:0;
 box(g,0,49,W,1,1);
 spr(g,SP_PIGBIG+g.save.pig,30,33-bob,false);
 spr(g,SP.BIGBOULDER,61,35,false);
 spr(g,SP.L_CARROT,84,40,false);spr(g,SP.L_LETTUCE,96,40,false);spr(g,SP.L_PEPPER,108,40,false);
 for(let x=2;x<W;x+=9)px(g,x+(x*7)%5,51+(x*3)%2,1);
 if(g.tick&16)ctxt(g,"PRESS OK",W/2,56,1,1);
 txt(g,"FLIPPER ZERO",1,27,1,1);
}
function drawMenu(g){
 const next=frontier(g);
 bar(g,"GUINEA PIG BOULDER GARDEN",0);
 for(let i=0;i<6;i++){
  const t=i===0?"PLAY "+(((next/PER_WORLD)|0)+1)+"-"+pad2(next%PER_WORLD+1):i===4?"SOUND: "+(g.save.sound?"ON":"OFF"):i===1?"LEVELS":i===2?"GUINEA PIG":i===3?"HOW TO PLAY":"CREDITS";
  if(i===g.sel)box(g,2,11+i*9,76,9,1);
  txt(g,t,6,13+i*9,1,i===g.sel?0:1);
 }
 spr(g,SP_PIGBIG+g.save.pig,89,14,false);
 ctxt(g,D.pigs[g.save.pig][0],104,34,1,1);
 spr(g,SP.MINISTAR,86,44,false);txt(g,countStars(g)+"/"+LEVEL_COUNT*3,94,44,1,1);
 spr(g,SP.S_GEM,86,52,false);txt(g,countRelics(g)+"/"+LEVEL_COUNT/3,94,53,1,1);
}
function drawLevels(g){
 const world=(g.sel/PER_WORLD)|0;
 bar(g,(world+1)+" "+D.worlds[world],0);
 if(firstFreeWorld(g,world,-1)!==world)sprC(g,SP.ARROW_L,2,2,0);
 if(firstFreeWorld(g,world,1)!==world)sprC(g,SP.ARROW_R,W-5,2,0);
 for(let i=0;i<PER_WORLD;i++){
  const lv=world*PER_WORLD+i,x=4+(i%6)*20,y=11+((i/6)|0)*22;
  frame(g,x,y,19,21,1);
  if(!playable(g,lv))spr(g,SP.LOCK,x+7,y+7,false);
  else{
   if(i===PER_WORLD-1)spr(g,SP.SKULL,x+6,y+3,false);else ctxt(g,""+(i+1),x+10,y+4,1,1);
   for(let k=0;k<3;k++)spr(g,k<g.save.stars[lv]?SP.MINISTAR:SP.MINISTAR0,x+1+k*6,y+13,false);
  }
  if(lv===g.sel)box(g,x+1,y+1,17,19,2);
 }
 /* about the chosen level */
 const lv=g.sel;
 if(!playable(g,lv))txt(g,"CLEAR THE LEVEL BEFORE IT FIRST",2,57,1,1);
 else{
  const t=lv%PER_WORLD===PER_WORLD-1?"BOSS: "+D.bossNames[world]:g.save.stars[lv]?"PAR "+D.levels[lv][2]+"  BEST "+g.save.best[lv]:"PAR "+D.levels[lv][2];
  txt(g,t,2,57,1,1);
  if(lv%3===2){ /* a treasure hides here: found or not */
   spr(g,SP.S_GEM,W-8,56,false);
   if(!(g.save.relics&(1<<((lv/3)|0))))txt(g,"?",W-13,57,1,1);
  }
 }
}
function drawPigs(g){
 const pig=g.sel;let n=0;
 for(let i=0;i<PIG_COUNT;i++)if(pigFree(g,i))n++;
 bar(g,"GUINEA PIG",0);
 spr(g,SP_PIGBIG+pig,6,11-((g.tick%24)<4?1:0),false);
 txt(g,D.pigs[pig][0],42,11,2,1);
 if(pig===g.save.pig)txt(g,"YOUR GUINEA PIG",42,22,1,1);
 wrap(g,D.pigs[pig][1],2,29,31,1,false);
 box(g,2,43,tw(D.pigs[pig][2],1)+4,7,1);
 txt(g,D.pigs[pig][2],4,44,1,0);
 wrap(g,D.pigs[pig][3],2,52,31,1,false);
 if(n>1){sprC(g,SP.ARROW_L,2,2,0);sprC(g,SP.ARROW_R,W-5,2,0)}
}
function drawHelp(g){
 const icons=[[SP.L_CARROT,SP.L_LETTUCE,SP.L_WATER,SP.L_BOULDER_GOAL],[SP.L_BOULDER,SP.STAR,SP.STAR,SP.STAR],[SP.L_FROG,SP.L_CRAB,SP.L_SCARAB,SP.L_JEWEL],[SP.L_CAT,SP.L_CAT_ON,SP.L_BUTTON,SP.SKULL]];
 bar(g,"HOW TO PLAY "+(g.page+1)+"/4",0);
 for(let i=0;i<4;i++)spr(g,icons[g.page][i],40+i*13,12,false);
 wrap(g,HELP[g.page],W/2,25,31,1,true);
 if(g.page>0)sprC(g,SP.ARROW_L,2,2,0);
 if(g.page<3)sprC(g,SP.ARROW_R,W-5,2,0);
}
function drawCredits(g){
 const scroll=(g.tick/3)|0;
 for(let i=0;i<CREDITS.length;i++){
  const y=H+i*9-scroll,t=CREDITS[i];
  if(y<-8||y>=H)continue;
  if(t[0]==='@'){const pig=+t[1];spr(g,SP_PIG+pig*4+((g.tick>>3)&1),40,y-2,false);txt(g,D.pigs[pig][0],54,y,1,1)}
  else if(t[0]==='#'){const w=+t[1];ctxt(g,D.worlds[w]+": "+D.bossNames[w],W/2,y,1,1)}
  else ctxt(g,t,W/2,y,1,1);
 }
}
function drawPause(g){
 box(g,28,5,72,54,0);frame(g,28,5,72,54,1);frame(g,30,7,68,50,1);
 for(let i=0;i<5;i++){
  const t=i===0?"RESUME":i===1?(g.boss?"RESTART ROUND":"RESTART"):i===2?"LEVELS":i===4?"QUIT":"SOUND: "+(g.save.sound?"ON":"OFF");
  if(i===g.sel)box(g,33,10+i*9,62,9,1);
  ctxt(g,t,W/2,12+i*9,1,i===g.sel?0:1);
 }
}
function drawWin(g){
 const world=(g.lv/PER_WORLD)|0,shown=(g.tick/8)|0;
 bar(g,g.boss?D.bossNames[world]+" DEFEATED!":"LEVEL "+(world+1)+"-"+pad2(g.lv%PER_WORLD+1)+" CLEAR!",0);
 drawStars(g,50,12,shown<g.starsWon?shown:g.starsWon,true);
 ctxt(g,"MOVES "+g.moves+"  PAR "+g.par,W/2,23,1,1);
 if(g.timed){const t3=D.levels[g.lv][3];ctxt(g,"TIME "+timeText(g.clock)+"  PAR "+((t3/60)|0)+":"+pad2(t3%60),W/2,30,1,1)}
 if(g.gotRelic){
  const t=D.treasures[world]+(g.newRelic?" FOUND!":""),w=tw(t,1)+10;
  spr(g,SP.L_GEM,((W-w)/2)|0,36,false);txt(g,t,(((W-w)/2)|0)+10,38,1,1);
 }else if(g.newBest)ctxt(g,"NEW BEST!",W/2,38,1,1);
 spr(g,SP_PIGBIG+g.save.pig,4,46-((g.tick%12)<4?2:0),false);
 txt(g,"OK: NEXT",92,49,1,1);txt(g,"BACK: LEVELS",76,57,1,1);
}
function drawRescue(g){
 const pig=g.card,lift=g.tick<15?0:(g.tick-15)*2,name=D.pigs[pig][0];
 spr(g,SP_PIGBIG+pig,49,14-(lift>24&&(g.tick%12)<4?2:0),false);
 if(lift<24){ /* the cage lifts off */
  for(let x=46;x<=82;x+=4)box(g,x,11-lift,1,22,1);
  box(g,46,11-lift,37,1,1);box(g,46,32-lift,37,1,1);
 }
 bar(g,"A FRIEND IS FREE!",0);
 ctxt(g,name,W/2,32,2,1);
 wrap(g,name+" JOINS THE TEAM! CHOOSE GUINEA PIG IN THE MENU TO PLAY AS "+name+".",W/2,44,31,1,true);
}
function drawEnding(g){
 bar(g,"THE GARDEN IS SAFE!",0);
 for(let i=0;i<PIG_COUNT;i++){const hop=((g.tick+i*5)%20)<5?2:0;spr(g,SP_PIG+i*4+((g.tick>>3)&1),30+i*15,16-hop,false)}
 box(g,20,25,88,1,1);
 wrap(g,"ALL SIX BOSSES ARE BEATEN AND ALL FIVE GUINEA PIGS ARE HOME. THANK YOU FOR PLAYING!",W/2,31,31,1,true);
 if(g.tick&16)ctxt(g,"OK",W/2,58,1,1);
}
function drawStudio(g){
 const stop=[44,60,76];
 ctxt(g,"INVICT",W/2,8,3,1);ctxt(g,"GAME STUDIO",W/2,27,1,1);
 box(g,30,52,68,1,1);
 for(let i=0;i<3;i++){ /* Yzma, Chicha and Kronk come and have a look */
  let x=-12-i*14+g.tick*2;const there=x>=stop[2-i];
  if(there)x=stop[2-i];
  spr(g,SP_PIG+i*4+(there?0:(g.tick>>2)&1),x,44-(there&&((g.tick+i*4)%16)<3?1:0),false);
 }
}
/* move the whole picture one pixel (dx and dy are -1, 0 or 1) */
function fbShift(g,dx,dy){
 const rb=16,f=g.fb;
 if(dy>0){f.copyWithin(rb,0,rb*(H-1));f.fill(0,0,rb)}
 else if(dy<0){f.copyWithin(0,rb,rb*H);f.fill(0,rb*(H-1),rb*H)}
 for(let y=0;dx&&y<H;y++){
  const o=y*rb;
  if(dx>0)for(let i=rb-1;i>=0;i--)f[o+i]=((f[o+i]<<1)|(i>0?f[o+i-1]>>7:0))&255;
  else for(let i=0;i<rb;i++)f[o+i]=((f[o+i]>>1)|(i<rb-1?(f[o+i+1]&1)<<7:0))&255;
 }
}
function render(g){
 if(g.st===St.Play||g.st===St.Pause){drawBoard(g);drawHud(g);drawFlights(g);drawToast(g);if(g.st===St.Pause)drawPause(g)}
 else{
  g.fb.fill(0);
  switch(g.st){
   case St.Studio:drawStudio(g);break;
   case St.Title:drawTitle(g);break;
   case St.Menu:drawMenu(g);break;
   case St.Levels:drawLevels(g);break;
   case St.Pigs:drawPigs(g);break;
   case St.Help:drawHelp(g);break;
   case St.Credits:drawCredits(g);break;
   case St.Card:drawLevelCard(g);break;
   case St.Win:drawWin(g);break;
   case St.Rescue:drawRescue(g);break;
   case St.Ending:drawEnding(g);break;
  }
 }
 drawDebug(g);
 if(g.shake>0){const dx=rndN(g,3)-1,dy=rndN(g,3)-1;fbShift(g,dx,dy)} /* the whole picture shakes when the boss slams */
}
/* one frame: the keys pressed since the last one, the game, the picture */
function gameFrame(g){const hit=g.keysHit;g.keysHit=0;g.tick++;update(g,hit);render(g)}
/* a new game on the studio screen. store(save) is called whenever the save changes */
function newGame(seed,save,store){
 const g={fb:new Uint8Array(W*H/8),bg:new Uint8Array(W*H/8),keysDown:0,keysHit:0,rng:seed>>>0,snd:0,quit:false,debug:false,save:save||newSave(),kept:null,store:store||null,
  st:St.Studio,tick:0,sel:0,page:0,card:0,konami:0,shake:0,
  lv:0,lw:0,lh:0,T:8,ox:0,oy:0,par:0,small:false,timed:false,hasRelic:false,gotRelic:false,
  cells:new Array(CELLS).fill(' '),items:new Array(CELLS).fill(''),bx:new Uint8Array(6),by:new Uint8Array(6),
  nb:0,px:0,py:0,face:1,anim:0,animDx:0,animDy:0,animB:-1,moves:0,pushes:0,vegLeft:0,repeatT:0,chill:0,defeatT:0,winT:0,toastT:0,starsWon:0,goalsT:0,
  clock:0,dirKey:0,queued:0,newBest:false,newRelic:false,toast:'',crit:[],ncrit:0,trait:0,stepLen:16,handover:7,
  boss:null,bstage:0,bphase:0,bhp:0,btimer:0,bclock:0,bnext:0,bwarn:0,bflash:0,bhit:0,bchain:0,blast:0,bphaseMoves:0,bphasePushes:0,
  bchainNow:false,bhint:false,bnag:false,bset:[0,0,0],slam:new Uint8Array(CELLS)};
 levelLoad(g,0);setState(g,St.Studio);
 return g;
}
const GPBG={D,St,Snd,W,H,newGame,newSave,gameFrame,levelLoad,setState,startLevel,step,toggleDebug,starsNow,levelComplete,BPlaying};
if(typeof module!=='undefined'&&module.exports)module.exports=GPBG;

/* ================= the part for the page ================= */
const root=typeof document!=='undefined'&&document.querySelector('[data-game="boulder-garden-flipper"]');
if(root){
const cv=root.querySelector('canvas.lcd'),cx=cv.getContext('2d'),img=cx.createImageData(W,H);
const ON=[28,18,8],OFF=[255,138,0];
const KEY='gpbgFlipper';
/* the progress is kept in this browser */
function load(){
 const s=newSave();
 try{const o=JSON.parse(localStorage.getItem(KEY)||'null');
  if(o&&o.v===1){s.pig=(o.pig|0)%PIG_COUNT;s.sound=o.sound?1:0;s.zoef=o.zoef?1:0;s.pepper=o.pepper?1:0;s.tips=o.tips|0;s.relics=o.relics|0;
   for(let i=0;i<LEVEL_COUNT;i++){s.stars[i]=Math.min(3,(o.stars&&o.stars[i])|0);s.best[i]=(o.best&&o.best[i])|0}}
 }catch(_){}
 return s;
}
function store(s){try{localStorage.setItem(KEY,JSON.stringify({v:1,pig:s.pig,sound:s.sound,zoef:s.zoef,pepper:s.pepper,tips:s.tips,relics:s.relics,stars:Array.from(s.stars),best:Array.from(s.best)}))}catch(_){}}
const g=newGame((Date.now()^(Math.random()*0x7fffffff))>>>0,load(),store);

/* --- input --- */
const KB={up:KUp,down:KDown,left:KLeft,right:KRight,ok:KOk,back:KBack};
const held={};
const dev=root.querySelector('.fz-dev');
const btns=[...root.querySelectorAll('[data-k]')];
const vis=(k,on)=>btns.forEach(b=>{if(b.dataset.k===k)b.classList.toggle('on',on)});
const down=k=>{if(held[k])return;held[k]=true;g.keysHit|=KB[k];if(k!=='back')g.keysDown|=KB[k];vis(k,true);wake()};
const up=k=>{held[k]=false;g.keysDown&=~KB[k];vis(k,false)};
btns.forEach(b=>{const k=b.dataset.k;
 b.addEventListener('pointerdown',e=>{e.preventDefault();try{b.setPointerCapture(e.pointerId)}catch(_){}down(k)});
 ['pointerup','pointercancel','lostpointercapture'].forEach(n=>b.addEventListener(n,()=>up(k)));
 b.addEventListener('contextmenu',e=>e.preventDefault());
});
/* the keyboard plays the game whose handheld is most on screen */
function mine(){let best=null,bv=0;document.querySelectorAll('.fz-dev').forEach(d=>{const r=d.getBoundingClientRect(),v=Math.max(0,Math.min(r.bottom,innerHeight)-Math.max(r.top,0))/Math.max(1,r.height);if(v>bv){bv=v;best=d}});return bv>.3&&best===dev}
const KM={ArrowLeft:'left',ArrowRight:'right',ArrowUp:'up',ArrowDown:'down',Enter:'ok',' ':'ok',Escape:'back',Backspace:'back',a:'left',d:'right',w:'up',s:'down'};
addEventListener('keydown',e=>{const k=KM[e.key];if(!k||e.ctrlKey||e.metaKey||e.altKey)return;const f=e.target.closest&&e.target.closest('a,input,textarea,select,button');if(f&&!f.closest('.fz-dev'))return;if(!mine())return;e.preventDefault();if(!e.repeat)down(k)});
addEventListener('keyup',e=>{const k=KM[e.key];if(k)up(k)});
addEventListener('blur',()=>Object.keys(held).forEach(up));

/* --- buzzer: every sound is a row of notes (name, milliseconds); 0 is a rest, a number alone is a buzz of the motor --- */
const NLL=(document.documentElement.lang||'').indexOf('nl')===0,UI=NLL?{snd:'Geluid: ',on:'aan',off:'uit',copied:'Gekopieerd',fail:'Kopiëren lukte niet'}:{snd:'Sound: ',on:'on',off:'off',copied:'Copied',fail:'Copy failed'};
const SEQ=[null,
 ['c3',10],['a5',10],['e3',25],['c2',25,'d2',25,'c2',25],['e5',25,'a5',25],['g5',25,'e5',25,'g5',25],['b6',25,'f#6',50],['c5',25,'g5',50],['e5',25,'c5',25],['c5',25,'e5',25],['a4',25],
 ['c5',50,'e5',50,'g5',50,'c6',100],['e6',50,'g6',50,'b6',50,'e7',100],[40,'g2',50],['c4',25,'g4',25,'c5',25,'g5',25,'c6',50],[100,'c2',50,'a1',50],['g5',25,'c5',25,'g4',50],
 [300,'e4',100,'c4',100,'g3',100],[450,'g4',50,'e4',50,'c4',50,'g3',50,'c3',250],
 ['c6',25,'g6',25,'c7',50,0,25,'c6',25,'g6',25,'c7',50,0,50,'c5',50,'e5',50,'g5',50,'c6',250],['g5',50,'c6',50,'e6',50,'g6',100,'e6',50,'g6',250]];
const NOTE={c:0,'c#':1,d:2,'d#':3,e:4,f:5,'f#':6,g:7,'g#':8,a:9,'a#':10,b:11};
const freq=n=>{const o=+n[n.length-1],k=NOTE[n.slice(0,-1)];return 440*Math.pow(2,(k-9)/12+o-4)};
let ac=null;
const snd=root.querySelector('.snd');
const label=()=>{if(snd){snd.textContent=UI.snd+(g.save.sound?UI.on:UI.off);snd.setAttribute('aria-pressed',String(!!g.save.sound))}};
if(snd)snd.addEventListener('click',()=>{g.save.sound=g.save.sound?0:1;store(g.save);label();wake()});
function wake(){if(!g.save.sound)return;try{ac=ac||new(window.AudioContext||window.webkitAudioContext)();if(ac.state==='suspended')ac.resume()}catch(_){}}
function play(id){
 const q=SEQ[id];if(!q||!g.save.sound)return;
 let i=0,t=0;
 if(typeof q[0]==='number'&&q[0]>0){try{navigator.vibrate&&navigator.vibrate(q[0])}catch(_){}i=1}
 if(!ac)return;
 try{const t0=ac.currentTime;
  for(;i<q.length;i+=2){const d=q[i+1]/1000;
   if(q[i]){const o=ac.createOscillator(),ga=ac.createGain();o.type='square';o.frequency.value=freq(q[i]);ga.gain.value=.035;o.connect(ga).connect(ac.destination);o.start(t0+t);o.stop(t0+t+d)}
   t+=d}
 }catch(_){}
}

/* --- the screen --- */
function flush(){const d=img.data,f=g.fb;for(let i=0;i<W*H;i++){const c=(f[i>>3]>>(i&7))&1?ON:OFF,j=i*4;d[j]=c[0];d[j+1]=c[1];d[j+2]=c[2];d[j+3]=255}cx.putImageData(img,0,0)}
/* off screen: pause, and stop drawing until the handheld is back in view */
let onscreen=true;
try{const io=new IntersectionObserver(es=>{for(const e of es){onscreen=e.isIntersecting;if(!onscreen){Object.keys(held).forEach(up);if(g.st===St.Play)setState(g,St.Pause)}}});io.observe(dev)}catch(_){}
let last=performance.now(),acc=0,sound0=g.save.sound;const DT=1000/FPS;
function loop(now){
 requestAnimationFrame(loop);
 if(!onscreen){last=now;return}
 acc+=Math.min(250,now-last);last=now;
 let drew=false;
 while(acc>=DT){gameFrame(g);acc-=DT;drew=true;if(g.snd){play(g.snd);g.snd=0}if(g.quit){g.quit=false;setState(g,St.Studio)}}
 if(drew){flush();if(g.save.sound!==sound0){sound0=g.save.sound;label()}}
}
label();gameFrame(g);flush();requestAnimationFrame(loop);

/* little pictures next to the rules: data-s holds the names of one or more pictures */
root.querySelectorAll('canvas[data-s]').forEach(c=>{
 const names=c.dataset.s.split(' '),k=c.getContext('2d'),n=c.width,id=k.createImageData(n,n),on=new Uint8Array(n*n);
 let tot=-1;for(const nm of names)tot+=D.sprs[SP[nm]][1]+1;
 let x0=(n-tot)>>1;
 for(const nm of names){const s=D.sprs[SP[nm]],y0=(n-s[2])>>1;for(let j=0;j<s[2];j++)for(let i=0;i<s[1];i++)if(D.px[s[0]+j*s[1]+i]==='X')on[(y0+j)*n+x0+i]=1;x0+=s[1]+1}
 for(let i=0;i<n*n;i++){const col=on[i]?ON:OFF,j=i*4;id.data[j]=col[0];id.data[j+1]=col[1];id.data[j+2]=col[2];id.data[j+3]=255}
 k.putImageData(id,0,0);
});
const cp=root.querySelector('.cp'),cmd=root.querySelector('.cmd');
if(cp&&cmd)cp.addEventListener('click',()=>{cp.dataset.label=cp.dataset.label||cp.textContent;const done=t=>{cp.textContent=t;setTimeout(()=>{cp.textContent=cp.dataset.label},2000)};
 try{navigator.clipboard.writeText(cmd.textContent).then(()=>done(UI.copied),()=>done(UI.fail))}catch(_){done(UI.fail)}});
}
}
