/* match_event_announce - For a match moment (kick-off after goal, throw-in, foul, offside, free kick, goal kick, corner, penalty, half time, full time) shows its caption picture and adds it to the match statistics. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

void caption_show(s32);
void match_stats_count(s32, s32);

void match_event_announce(u32 arg0, s32 arg1) {
    switch (arg0) {
    case 0:
        caption_show(4);
        break;
    case 1:
        caption_show(6);
        break;
    case 2:
        match_stats_count(2, arg1 ^ 1);
        caption_show(1);
        break;
    case 3:
        match_stats_count(3, arg1 ^ 1);
        caption_show(5);
        break;
    case 5:
        caption_show(2);
        break;
    case 6:
        match_stats_count(arg0, arg1);
        caption_show(0);
        break;
    case 4:
    case 7:
        match_stats_count(arg0, arg1);
        break;
    case 8:
        caption_show(3);
        break;
    case 9:
        caption_show(7);
        break;
    }
}
