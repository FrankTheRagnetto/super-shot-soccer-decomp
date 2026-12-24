/* player_turn_anim_start - When a player starts running toward his spot, turns him with a small-turn pose, or a left or right turning pose for a big turn. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 dir;    /* 0x0A */
    u8 padC[0x34 - 0xC];
    s32 unk34;
    u8 pad38[4];
    s32 unk3C;
} Obj;

s32 angle_diff(s16, s16);
s32 angle_sub_signed(s16, s16);
void player_anim_start_turned(Obj *, u8, s32, s32, s32, s32);

void player_turn_anim_start(Obj *o, u8 arg1, s16 dir) {
    s32 anim;

    o->unk34 = o->unk3C;
    if ((s16)angle_diff(o->dir, dir) < 0x300) {
        anim = 0xE8;
    } else if (angle_sub_signed(o->dir, dir) > 0) {
        anim = 0xEA;
    } else {
        anim = 0xEB;
    }
    o->unk4 = dir;
    o->unk6 = dir;
    player_anim_start_turned(o, arg1, anim, 0x1C5, 0xE3, 0);
}
