/* pose_blend_step - While a player changes from one move to another, brings his body position and 15 joints a step closer to the new move's pose so the change looks smooth. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 pad0[0xA]; u16 unk0A; u8 padC[0x6E - 0xC]; u16 unk6E; u8 unk70; u8 pad71[8]; u8 unk79; } Obj;
typedef struct { s32 x, y, z, pad; } Vec;
typedef struct { s16 x, y, z; s8 a, len, b; u8 pad9[2]; s8 rot[15][3]; } Key;
extern s16 D_800FA660[][15][4];
extern s16 D_800FB408[15][4];
extern Vec D_800FB128[];
extern s32 D_800FB298[][4];
extern u16 D_800D0A5C[];
extern u8 D_800D0A70[];
extern u16 D_800FB4F2;
s16 func_8001D768(s16, s16, s32);
int rsin();
int rcos_v3();

void func_8001D7D8(Obj *o, Key *k, u8 slot)
{
    s16 (*p)[4] = D_800FA660[slot];
    u16 w = D_800D0A5C[o->unk79];
    u16 inv = 16 - w;
    s16 base = o->unk0A - D_800FB4F2;
    Vec *t = &D_800FB128[slot];
    s32 *r = D_800FB298[slot];
    s16 ang;
    s32 i;
    s32 j;

    if (!(o->unk6E & 1)) {
        t->x = (t->x * inv + k->x * w) >> 4;
        t->y = (t->y * inv + k->y * w) >> 4;
        t->z = (t->z * inv + k->z * w) >> 4;
        ang = base + (k->a << 4);
        r[0] = (r[0] * inv + rsin(ang) * k->len * w) >> 4;
        r[1] = (r[1] * inv + rcos_v3(ang) * k->len * w) >> 4;
        ang = base + (k->b << 4);
        r[2] = (r[2] * inv + rsin(ang) * k->len * w) >> 4;
        r[3] = (r[3] * inv + rcos_v3(ang) * k->len * w) >> 4;
        for (i = 0; i < 15; i++, p++) {
            (*p)[0] = func_8001D768((*p)[0], k->rot[i][0] << 4, w);
            (*p)[1] = func_8001D768((*p)[1], k->rot[i][1] << 4, w);
            (*p)[2] = func_8001D768((*p)[2], k->rot[i][2] << 4, w);
        }
        if (o->unk70 & 0x10) {
            D_800FB408[8][0] = D_800FA660[slot][8][0] = k->rot[8][0] << 4;
            D_800FB408[8][1] = D_800FA660[slot][8][1] = k->rot[8][1] << 4;
            D_800FB408[8][2] = D_800FA660[slot][8][2] = k->rot[8][2] << 4;
        }
    } else {
        t->x = (t->x * inv - k->x * w) >> 4;
        t->y = (t->y * inv + k->y * w) >> 4;
        t->z = (t->z * inv + k->z * w) >> 4;
        ang = base - (k->a << 4);
        r[0] = (r[0] * inv + rsin(ang) * k->len * w) >> 4;
        r[1] = (r[1] * inv + rcos_v3(ang) * k->len * w) >> 4;
        ang = base - (k->b << 4);
        r[2] = (r[2] * inv + rsin(ang) * k->len * w) >> 4;
        r[3] = (r[3] * inv + rcos_v3(ang) * k->len * w) >> 4;
        for (i = 0; i < 15; i++, p++) {
            j = D_800D0A70[i];
            (*p)[0] = func_8001D768((*p)[0], k->rot[j][0] << 4, w);
            (*p)[1] = func_8001D768((*p)[1], -(k->rot[j][1] << 4), w);
            (*p)[2] = func_8001D768((*p)[2], -(k->rot[j][2] << 4), w);
        }
        if (o->unk70 & 0x10) {
            D_800FB408[8][0] = D_800FA660[slot][8][0] = k->rot[8][0] << 4;
            D_800FB408[8][1] = D_800FA660[slot][8][1] = -(k->rot[8][1] << 4);
            D_800FB408[8][2] = D_800FA660[slot][8][2] = -(k->rot[8][2] << 4);
        }
    }
}
