/* objects_move_all - Each frame moves every player on the pitch (speed, direction, jumping and landing), then moves the ball and recomputes where it will go. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x40 - 0x38];
    s32 unk40[8];
    s16 unk60; s16 pad62; s16 unk64;
    u8 pad66[0x6C - 0x66];
    u16 unk6C; u16 unk6E;
    u8 pad70[0x73 - 0x70];
    u8 unk73; u16 unk74;
    u8 pad76[0x80 - 0x76];
    s16 unk80; s16 unk82; s32 unk84;
    u8 pad88[0x8C - 0x88];
    s32 unk8C; s32 unk90; s32 unk94; s32 target_x; s32 target_y;
    u8 padA0[0xB8 - 0xA0];
    s32 unkB8; u8 padBC; u8 unkBD; u8 padBE; u8 unkBF; u8 shot_power; u8 padC1; u8 unkC2; u8 unkC3[5];
    u8 padC8; s8 unkC9; u8 formation; u8 padCB; s32 unkCC; u8 unkD0; u8 kick; u8 unkD2;
    u8 padD3[0xD8 - 0xD3];
    s32 prev_x; s32 prev_y; s32 prev_z;
    u8 padE4[0x100 - 0xE4];
} Obj;
extern Obj D_800F7D28[24];
int rsin(int); int rcos_v3(int); int fixed_mul(int, int);
void ball_move_step(void); void ball_predict_path(void);

void objects_move_all(void)
{
    Obj *o;
    s32 i;
    s32 sp;

    o = D_800F7D28;
    for (i = 0x16; i >= 0; i--, o++) {
        if (o->flags & 0x8000) {
            if (o->unkBD != 0) {
                o->unkBD--;
            }
            sp = o->speed + o->accel;
            if (o->unk2C < sp) {
                if (o->accel < sp - o->unk2C) {
                    if (o->accel > 0) {
                        sp -= o->accel * 2;
                    }
                } else {
                    sp = o->unk2C;
                }
            } else if (sp < 0) {
                o->accel = 0;
                sp = 0;
            }
            if (o->speed != 0) {
                o->x -= fixed_mul(rsin(o->heading), o->speed);
                o->y -= fixed_mul(rcos_v3(o->heading), o->speed);
            }
            o->z += o->vz;
            o->vz -= o->gravity;
            if (o->z <= 0) {
                o->vz = 0;
                o->z = 0;
            }
            o->speed = sp;
        }
    }
    ball_move_step();
    ball_predict_path();
}
