/* ball_straight_at_player_check_unused - A left-over check, switched off in the finished game, that would tell whether the ball is flying straight at a player through the middle of the pitch; it always answers "no". */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct {
    s8 a;
    s8 b;
    s8 pad[4];
} Flag6;

typedef struct {
    u8 pad0[4];
    s16 f4;
    u8 pad6[0x16];
    s32 f1C;
    u8 pad20[0x4C];
    u16 f6C;
    u8 pad6E[0x92];
} Obj;

extern Flag6 D_80102850[];
extern s16 D_800F9560[];
extern Obj D_800F7D28[];
s32 angle_diff(s16, s16);
void obj_in_attacking_half(void *, s32);

s32 ball_straight_at_player_check_unused(void *arg0, u8 arg1) {
    s32 i;

    i = arg1 >= 11;
    if (D_80102850[i].a == 0 && D_80102850[i].b == 0) {
        if ((s16)angle_diff(D_800F9560[arg1] + 0x800, D_800F7D28[23].f4) < 0x71) {
            if (D_800F7D28[23].f6C >= 0x1A) {
                if (D_800F7D28[23].f1C > -0xB83C10) {
                    if (D_800F7D28[23].f1C < 0xB83C10) {
                        obj_in_attacking_half(arg0, arg1);
                    }
                }
            }
        }
    }
    return -1;
}
