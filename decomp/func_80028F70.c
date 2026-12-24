/* player_set_target_offset - Sends an idle or roaming player to a spot at a given distance from where the play restarted, kept inside the pitch. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct Obj {
    u16 flags;       /* 0x00 */
    u8  unk02;       /* 0x02 */
    u8  action;      /* 0x03 */
    u8  pad04[0x98 - 0x04];
    s32 target_x;    /* 0x98 */
    s32 target_y;    /* 0x9C */
    s32 offset_x;    /* 0xA0 */
    s32 offset_y;    /* 0xA4 */
    u8  padA8[0xCA - 0xA8];
    u8  formation;   /* 0xCA */
    u8  padCB[0x100 - 0xCB];
} Obj;

extern Obj D_800F7D28[24];
extern s32 D_800F7C68[2];

void player_set_target_offset(u8 action, u8 formation, s8 side, u8 i, s32 dx, s32 dy)
{
    s32 x;
    s32 y;
    u8 a;

    a = D_800F7D28[i].action;
    if (a != 0 && a != 2 && a != 3 && a != 0x10 && a != 0x11) {
        return;
    }
    if (a != 0) {
        D_800F7D28[i].action = action;
    }
    D_800F7D28[i].formation = formation;
    if (side == 1) {
        dx = -dx;
        dy = -dy;
    }
    D_800F7D28[i].offset_x = dx;
    D_800F7D28[i].offset_y = dy;
    x = D_800F7C68[0] + dx;
    y = D_800F7C68[1] + dy;
    if (x > 0x1AEEEF0) {
        x = 0x1AEEEF0;
    } else if (x < -0x1AEEEF0) {
        x = -0x1AEEEF0;
    }
    if (y < -0x1199778) {
        y = -0x1199778;
    } else if (y > 0x1199778) {
        y = 0x1199778;
    }
    D_800F7D28[i].target_x = x;
    D_800F7D28[i].target_y = y;
}
