/* obstacle_ahead_find_unused - Unused leftover: would look for another player standing close in front of a player and in his way, and remember who, how far and in which direction; nothing in the game calls it. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct {
    u16 flags;
    s16 unk02;
    s16 heading;
    u8 pad06[0x12];
    s32 x;
    s32 y;
    u8 pad20[0xB8 - 0x20];
    u32 unkB8;
    u8 padBC[0x100 - 0xBC];
} Obj;

typedef struct {
    u16 idx;
    s32 dist;
    s16 angle;
} Found;

extern u32 D_800EC598[][22];
extern Obj D_800F7D28[24];
extern s32 D_800F7D44[];
extern Found D_800FC3C8;
int ratan2_v4();
int angle_diff();
int rsin();

s32 obstacle_ahead_find_unused(Obj *arg0, u8 arg1)
{
    u16 i;
    s16 ang;
    s16 d;
    u32 *p;
    s32 row;
    Obj *base;
    Found *f;
    Obj *o;
    u32 z;

    for (i = 0; i < 22; i++) {
        row = arg1 * 0x58;
        base = D_800F7D28;
        f = &D_800FC3C8;
        if (arg1 != i) {
            p = (u32 *)((i << 2) + row + (u32)D_800EC598);
            if (*p < 0x1000 && *p <= arg0->unkB8) {
                z = i << 8;
                do { o = (Obj *)((s32)base - -z); } while (0);
                z += (u32)D_800F7D44;
                ang = ratan2_v4(arg0->x - o->x, arg0->y - *(s32 *)z);
                d = angle_diff(ang, arg0->heading);
                if ((u16)d < 0x400) {
                    if (rsin(d) * *p < 0x4000000) {
                    D_800FC3C8.idx = i;
                    f->dist = *p;
                    f->angle = ang;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
