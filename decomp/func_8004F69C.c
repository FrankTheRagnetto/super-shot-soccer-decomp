/* player_knocked_by_ball - Knocks a player over when a ball he can't control hits him: forward if he faces the way the ball travels, otherwise thrown backwards, and he can't be picked meanwhile. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags;
    u8 unk2;
    u8 pad3;
    s16 angle;
    s16 unk6;
    s16 pad8;
    s16 unkA;
    u8 padC[0x30 - 0xC];
    s32 unk30;
    s32 unk34;
    u8 pad38[0x82 - 0x38];
    s16 unk82;
    u8 pad84[0xBD - 0x84];
    u8 unkBD;
    u8 padBE;
    u8 unkBF;
    u8 padC0[2];
    u8 unkC2;
    u8 padC3[0x100 - 0xC3];
} Obj;

extern Obj D_800F7D28[];
extern void D_80036434();
s32 angle_diff(s16, s16);
void match_event_push(s32, s32, s32);
void player_task_start(void (*)(), Obj *, s32);

void player_knocked_by_ball(u8 arg0) {
    Obj *obj;

    obj = &D_800F7D28[arg0];
    if ((s16)angle_diff(obj->unkA, D_800F7D28[23].angle) < 0x200) {
        obj->unkC2 = 4;
        obj->unk6 = D_800F7D28[23].angle;
        obj->unk30 = 0x3C000;
        obj->unk34 = -0x6000;
    } else {
        obj->unkC2 = 5;
        obj->unk6 = D_800F7D28[23].angle + 0x800;
        obj->unk30 = 0x28000;
        obj->unk34 = -0xC000;
    }
    obj->angle = D_800F7D28[23].angle;
    obj->flags |= 0x2000;
    obj->unkBD = 0xA;
    obj->unk2 = obj->unkBF = 0x17;
    obj->unk82 = D_800F7D28[23].angle;
    match_event_push(7, arg0, 0);
    player_task_start(D_80036434, &D_800F7D28[arg0], arg0);
}
