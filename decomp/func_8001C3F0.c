/* player_anim_start_turned - Starts a new body animation on a player and, if the old move had clearly twisted his body round, makes him face that way first so he does not snap back; nearly every move uses it. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x6E - 0xC];
    u16 unk6E;
    u8 unk70;
    u8 unk71;
    union { s16 h; struct { u8 b0, b1; } b; } unk72;
    u16 unk74;
    u16 unk76;
    u8 unk78;
    u8 unk79;
    u8 unk7A;
    u8 pad7B[3];
    s16 unk7E;
    u8 pad80[8];
    u8 *unk88;
} Anim;

typedef struct {
    u8 pad[0x40];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 pad46[0x78 - 0x46];
} Ent78;

extern Ent78 D_800FA660[];
extern u8 *D_800F9528;
int fade_visible_check();

void player_anim_start_turned(Anim *arg0, u8 arg1, u16 arg2, u16 arg3, s16 arg4, u8 arg5) {
    u8 flag;
    s32 v, w, r;
    u32 a2 = arg2;
    u8 *p;
    u8 *q;
    u8 t;
    u16 idx;

    flag = 0;
    if (a2 >= 0x200) {
        a2 = 0xFA;
    }
    arg0->unk76 = arg0->unk6E;
    arg0->unk78 = arg0->unk72.b.b1;
    do {
    arg0->unk79 = (fade_visible_check() == 0) << 2;
    arg0->unk7A = 0;
    q = arg0->unk88;
    q += (arg0->unk72.b.b1 >> 1) * 0x38;
    } while (0);
    v = q[0xA] << 4;
    if ((u32)(v - 0xE4) < 0xE38) {
        if (arg0->unk70 & 0x20) {
            v = -v;
        }
        flag = 0x10;
        w = v + *(u16 *)&arg0->unkA;
        arg0->unkA = w;
        D_800FA660[arg1].unk42 = 0;
        D_800FA660[arg1].unk40 = 0;
        D_800FA660[arg1].unk44 = 0;
    }
    w = arg5 & 1;
    do {
    r = w ^ a2;
    a2 = r;
    } while (0);
    do {
    arg0->unk72.h = (arg5 & 0xFE) << 7;
    idx = a2 >> 1;
    } while (0);
    p = D_800F9528;
    arg0->unk6E = a2;
    arg0->unk74 = arg3;
    arg0->unk7E = arg4;
    q = ((u8 **)p)[idx];
    p += (u32)q;
    arg0->unk71 = t = *p++;
    if (t < (arg5 >> 1)) {
        arg0->unk72.h = 0;
    }
    arg0->unk70 = flag | *p++;
    if (a2 & 1) {
        arg0->unk70 |= 0x20;
    }
    arg0->unk88 = p;
}
