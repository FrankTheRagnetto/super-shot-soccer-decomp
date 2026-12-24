/* ai_tackle_choose - Decides whether a computer defender near the ball carrier uses a special move, a sliding tackle or a standing challenge, or waits, by chances from his team's behaviour record adjusted for distance and for how the two players face. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;

u32 ai_offball_special_try(void *, u8, s32);
u8 percent_scale_u8(u8, u16);
u16 angle_diff(s16, s16);
u8 rand_byte(void);

extern u16 D_800FB536;
extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];

u8 ai_tackle_choose(Obj *arg0, u8 arg1, u8 *arg2) {
    u8 t[0x20];
    u32 r;
    u32 d;
    u16 k;
    s16 a;
    s16 b;
    u8 n;

    if (D_800FB536 != 9) return 0;
    r = ai_offball_special_try(arg0, arg1, 0);
    if (r != 0x6A) return (u8)(r | 0x80);
    d = D_800E9780[arg1];
    if (d > 0x718E4) return 0;
    t[0xE] = arg2[0xE];
    t[0xF] = arg2[0xF];
    t[0x10] = arg2[0x10];
    t[0x11] = arg2[0x11];
    if (d <= 0x28D70) {
        k = 200;
        if (D_800F7D28[D_800F0F42].speed == 0) k = 400;
        t[0xF] = percent_scale_u8(t[0xF], k);
        t[0x10] = percent_scale_u8(t[0x10], k);
        t[0x11] = percent_scale_u8(t[0x11], k);
    }
    a = angle_diff(arg0->unk0A, D_800F9560[arg1]);
    b = angle_diff(arg0->unk0A, D_800F7D28[D_800F0F42].unk0A + 0x800);
    n = a > 0x200;
    if (a > 0x600) n++;
    if (b > 0x200) n += 3;
    if (b > 0x600) n += 3;
    switch (n) {
    case 0:
        t[0x10] = percent_scale_u8(t[0x10], 0x1E);
    case 3:
        if (D_800E9780[arg1] <= 0xA28F) return 3;
        if (D_800E9780[arg1] > 0x28D70) break;
        t[0x11] = percent_scale_u8(t[0x11], 200);
        break;
    case 1:
    case 7:
        if (D_800E9780[arg1] <= 0x12320) t[0x10] = percent_scale_u8(t[0x10], 0x96);
        t[0xF] = percent_scale_u8(t[0xF], 0x1E);
        break;
    case 5:
        t[0x10] = percent_scale_u8(t[0x10], 0x1E);
    case 2:
        t[0xF] = percent_scale_u8(t[0xF], 0x1E);
        t[0x11] = percent_scale_u8(t[0x11], 0x1E);
        break;
    case 4:
    case 6:
        t[0xF] = percent_scale_u8(t[0xF], 0x14);
        t[0x11] = percent_scale_u8(t[0x11], 0x14);
        t[0x10] = percent_scale_u8(t[0x10], 0x14);
        break;
    case 8:
        t[0xF] = percent_scale_u8(t[0xF], 0x14);
        t[0x11] = percent_scale_u8(t[0x11], 0x14);
        t[0x10] = percent_scale_u8(t[0x10], 0x32);
        break;
    }
    if (rand_byte() < t[0xF]) return 1;
    if (d > 0x4840 && rand_byte() < t[0x11]) return 3;
    return 0;
}
