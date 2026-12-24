/* players_anim_update - Each frame moves every player's body animation forward, turns his body toward the way he should face, and makes him turn his head to look at the ball. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; u16 unk0C;
    u8 pad0E[0x10 - 0x0E];
    s16 unk10; s16 unk12;
    u8 pad14[0x20 - 0x14];
    s32 z;
    u8 pad24[0x6E - 0x24];
    u16 unk6E;
    u8 unk70; u8 unk71;
    union { u16 w; struct { u8 lo; u8 hi; } b; } unk72;
    u16 unk74;
    u8 pad76[0x79 - 0x76];
    u8 unk79; u8 unk7A; u8 unk7B; u16 unk7C; s16 unk7E;
    u8 pad80[0x100 - 0x80];
} Obj;

extern s8 D_8010C7B4;
s16 angle_midpoint(s16, s16);
u16 angle_diff(s16, s16);
s16 angle_sub_signed(s16, s16);
int fixed_mul();
int player_anim_start_turned();
int ratan2_v4();

extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];
extern u8 D_800FA490[];
extern s8 D_800D3404[];

void players_anim_update(void) {
    Obj *p;
    u16 i;
    s32 s;
    s32 sq;
    u8 f;
    s16 r;
    s16 a;

    s = fixed_mul(D_800F7D28[23].z - 0xE147A, 0xCCC) >> 12;
    if (s > 0) {
        sq = s * s;
    } else {
        sq = -(s * s);
    }
    p = D_800F7D28;
    for (i = 0; i < 23; p++, i++) {
        if (!(p->flags & 0x8000)) continue;
        f = p->unk70;
        if (!(f & 0x80)) {
            p->unk72.w += p->unk74;
            if (p->unk72.b.hi >= p->unk71) {
                if (f & 0x40) {
                    p->unk72.b.hi -= p->unk71;
                } else {
                    p->unk72.b.hi = p->unk71 - 1;
                    if (p->unk7A == 1) {
                        player_anim_start_turned(p, (u8)i, p->unk7C, 0x100, 0xE3, p->unk7B);
                    } else {
                        p->unk70 = f | 0x80;
                    }
                }
            }
            if (p->unk79 != 0) {
                p->unk79--;
                if (p->unk79 == 0) p->unk70 &= 0xEF;
            }
        }
        r = p->unk7E;
        a = angle_diff(p->unk0A, p->spin);
        if (a < r) {
            p->unk0A = p->spin;
        } else if (angle_sub_signed(p->unk0A, p->spin) < 0) {
            p->unk0A = r + p->unk0A;
        } else {
            p->unk0A = p->unk0A - r;
        }
        if (D_800FA490[i] != 3 && D_800F0F42 != i && D_8010C7B4 == 0 && D_800D3404[p->unk6E >> 1] == 1) {
            r = angle_diff(p->unk0A, D_800F9560[i]);
            a = ratan2_v4(-sq, D_800E9780[i]);
            if (a > 0x155) a = 0x155;
            if (a < -0x200) a = -0x200;
            p->unk10 = angle_midpoint(p->unk10, a);
            if (r > 0x38E) r = 0x38E;
            if (angle_sub_signed(p->unk0A, D_800F9560[i]) < 0) {
                p->unk12 = angle_midpoint(p->unk12, r);
            } else {
                p->unk12 = angle_midpoint(p->unk12, -r);
            }
        } else {
            p->unk12 = angle_midpoint(p->unk12, 0);
            p->unk10 = angle_midpoint(p->unk10, 0);
        }
        a = p->unk0C & 0xFFF;
        if (!(p->unk0C & 0x8000)) {
            if (a < 0x800) {
                if (a < 0x16) a = 0;
                else a -= 0x16;
            } else {
                if (a >= 0xFEB) a = 0;
                else a += 0x16;
            }
        }
        p->unk0C = a;
    }
}
