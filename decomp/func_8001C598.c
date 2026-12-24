/* player_anim_start_add_turn - Starts a new body animation on a player, always adding the body turn reached in the old move to the way he faces, so spins and turns carry on smoothly. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    u8 pad0C[0x6E - 0xC];
    u16 anim; u8 fl; u8 b71;
    union { s16 s; u8 b[2]; } u72;
    u16 a74; u16 prev; u8 b78; u8 b79; u8 b7A; u8 pad7B[3]; s16 s7E;
    u8 pad80[8]; u8 *p88;
} O;
typedef struct {
    u8 pad[0x40];
    s16 f40; s16 f42; s16 f44;
    u8 pad46[0x78 - 0x46];
} B;
typedef struct { u8 b[0x38]; } S38;
extern B D_800FA660[];
extern u8 *D_800F9528;
int fade_visible_check();

void player_anim_start_add_turn(O *arg0, u8 idx, u32 arg2, u16 arg3, s16 arg4, u8 arg5) {
    u8 *p;
    u8 *q;
    s16 d;
    u16 n;
    u16 h;
    s32 o;
    s32 b;
    s32 k;

    n = arg2;
    if (n >= 0x200) {
        n = 0xFA;
    }
    arg0->b7A = 0;
    arg0->b78 = arg0->u72.b[1];
    arg0->prev = arg0->anim;
    arg2 = (u32)arg0->p88;
    arg2 += (arg0->u72.b[1] >> 1) * 0x38;
    d = ((u8 *)arg2)[0xA] << 4;
    if (arg0->fl & 0x20) {
        d = -d;
    }
    arg0->fA += d;
    D_800FA660[idx].f42 = 0;
    D_800FA660[idx].f40 = 0;
    D_800FA660[idx].f44 = 0;
    arg0->b79 = (fade_visible_check() == 0) << 2;
    n = (arg5 & 1) ^ n;
    h = n >> 1;
    arg0->u72.s = (arg5 & 0xFE) << 7;
    do { } while (0);
    q = D_800F9528;
    arg0->anim = n;
    arg0->a74 = arg3;
    arg0->s7E = arg4;
    p = q + ((s32 *)q)[h];
    d = *p++;
    arg0->b71 = d;
    b = *p++;
    d = b | 0x10;
    arg0->fl = d;
    if (n & 1) {
        arg0->fl = d | 0x20;
    }
    arg0->p88 = p;
}
