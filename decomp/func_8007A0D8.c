/* penalty_aim_get - Works out where a penalty is aimed from the kicker's chosen direction: one side of the goal, the middle or the other side, with a small random error. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x82]; s16 unk82; u8 pad84[0x7C]; } Obj;
extern Obj D_800F9428;
u8 player_attack_dir(s32);
int angle_from_point(Obj *, s32, s32);
u8 rand_below(u8);
s16 kick_direction_from_input(Obj *, u8, s32);
void penalty_aim_get(Obj *arg0, u8 arg1) {
    s32 b;
    s32 c;
    s32 angle;
    angle = kick_direction_from_input(arg0, arg1, 0);
    b = player_attack_dir(arg1) == 0 ? -0x1C00000 : 0x1C00000;
    angle = ((angle + 0x100) >> 9) & 7;
    switch (angle) {
    case 0:
    case 1:
    case 7:
        c = -0x1A485C;
        arg0->unk82 = 1;
        break;
    case 2:
    case 6:
        c = 0;
        arg0->unk82 = 0;
        break;
    case 3:
    case 4:
    case 5:
        c = 0x1A485C;
        arg0->unk82 = 2;
        break;
    }
    angle_from_point(&D_800F9428, b, c + ((rand_below(0xBF) - 0x5F) << 12));
}
