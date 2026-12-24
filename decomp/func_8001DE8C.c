/* replay_pose_blend_step - During an action replay, mixes the old move's pose with the new one for a player who is changing move, averaging it with the pose already shown so it stays smooth. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 *D_800F9528;
extern u16 D_800D0A5C[];
extern u8 D_800D0A70[];
extern u16 D_800FB4F2;
extern s32 D_800FB480[3];
extern s32 D_800FB4B0[4];
extern s16 D_800FB408[15][4];
extern s16 D_800FA660[][15][4];
extern s32 D_800FB128[][4];
extern s32 D_800FB298[][4];
extern s8 D_800FBE4D;
int rsin(int);
int rcos_v3(int);
int func_8001D768(int, int, int);
int func_8004CA70(int, int);

#define SX(b) ((s32)((b) << 24) >> 20)
#define NX(b) ((-((s32)((b) << 24) >> 4)) >> 16)

void func_8001DE8C(u8 *arg0, u8 *arg1, u8 arg2)
{
    s32 n;
    s16 *src;
    s16 *dst;
    u16 w;
    s32 iw;
    s16 ang;
    s16 a;
    s32 i;
    s32 j;
    s32 k;
    u8 *p;
    s32 *v;
    s32 *v2;

    n = *(u16 *)(arg0 + 0x76) >> 1;
    p = D_800F9528 + *(s32 *)(D_800F9528 + n * 4) + 2;
    src = &D_800FB408[0][0];
    p += (arg0[0x78] >> 1) * 0x38;
    w = D_800D0A5C[arg0[0x79]];
    iw = (u16)(0x10 - w);
    ang = *(u16 *)(arg0 + 0xA) - D_800FB4F2;
    k = ((*(u16 *)(arg0 + 0x6E) & 1) << 1) | (*(u16 *)(arg0 + 0x76) & 1);
    dst = src;
    switch (k) {
    case 0: {
        D_800FB480[0] = (*(s16 *)(p + 0) * iw + *(s16 *)(arg1 + 0) * w) >> 4;
        D_800FB480[1] = (*(s16 *)(p + 2) * iw + *(s16 *)(arg1 + 2) * w) >> 4;
        D_800FB480[2] = (*(s16 *)(p + 4) * iw + *(s16 *)(arg1 + 4) * w) >> 4;
        a = ang + SX(arg1[6]);
        D_800FB4B0[0] = rsin(a) * (s8)arg1[7];
        D_800FB4B0[1] = rcos_v3(a) * (s8)arg1[7];
        a = ang + SX(arg1[8]);
        D_800FB4B0[2] = rsin(a) * (s8)arg1[9];
        D_800FB4B0[3] = rcos_v3(a) * (s8)arg1[9];
        for (i = 0; i < 15; i++) {
            u8 *q0 = p + 0xB; u8 *q1 = p + 0xC; u8 *q2 = p + 0xD; u8 *r0 = arg1 + 0xB; u8 *r1 = arg1 + 0xC; u8 *r2 = arg1 + 0xD; dst[0] = func_8001D768(SX(q0[i * 3]), SX(r0[i * 3]), w);
            dst[1] = func_8001D768(SX(q1[i * 3]), SX(r1[i * 3]), w);
            dst[2] = func_8001D768(SX(q2[i * 3]), SX(r2[i * 3]), w);
            dst += 4;
        }
        } break;
    case 1: {
        D_800FB480[0] = (-*(s16 *)(p + 0) * iw + *(s16 *)(arg1 + 0) * w) >> 4;
        D_800FB480[1] = (*(s16 *)(p + 2) * iw + *(s16 *)(arg1 + 2) * w) >> 4;
        D_800FB480[2] = (*(s16 *)(p + 4) * iw + *(s16 *)(arg1 + 4) * w) >> 4;
        a = ang + SX(arg1[6]);
        D_800FB4B0[0] = rsin(a) * (s8)arg1[7];
        D_800FB4B0[1] = rcos_v3(a) * (s8)arg1[7];
        a = ang + SX(arg1[8]);
        D_800FB4B0[2] = rsin(a) * (s8)arg1[9];
        D_800FB4B0[3] = rcos_v3(a) * (s8)arg1[9];
        for (i = 0; i < 15; i++) {
            u8 *q0 = p + 0xB; u8 *q1 = p + 0xC; u8 *q2 = p + 0xD; u8 *r0 = arg1 + 0xB; u8 *r1 = arg1 + 0xC; u8 *r2 = arg1 + 0xD; s32 t;
            j = D_800D0A70[i];
            dst[0] = func_8001D768(SX(q0[t = j * 3]), SX(r0[i * 3]), w);
            dst[1] = func_8001D768(NX(q1[t]), SX(r1[i * 3]), w);
            dst[2] = func_8001D768(NX(q2[t]), SX(r2[i * 3]), w);
            dst += 4;
        }
        } break;
    case 2: {
        D_800FB480[0] = (*(s16 *)(p + 0) * iw - *(s16 *)(arg1 + 0) * w) >> 4;
        D_800FB480[1] = (*(s16 *)(p + 2) * iw + *(s16 *)(arg1 + 2) * w) >> 4;
        D_800FB480[2] = (*(s16 *)(p + 4) * iw + *(s16 *)(arg1 + 4) * w) >> 4;
        a = ang - SX(arg1[6]);
        D_800FB4B0[0] = rsin(a) * (s8)arg1[7];
        D_800FB4B0[1] = rcos_v3(a) * (s8)arg1[7];
        a = ang - SX(arg1[8]);
        D_800FB4B0[2] = rsin(a) * (s8)arg1[9];
        D_800FB4B0[3] = rcos_v3(a) * (s8)arg1[9];
        for (i = 0; i < 15; i++) {
            u8 *q0 = p + 0xB; u8 *q1 = p + 0xC; u8 *q2 = p + 0xD; u8 *r0 = arg1 + 0xB; u8 *r1 = arg1 + 0xC; u8 *r2 = arg1 + 0xD; s32 t;
            j = D_800D0A70[i];
            dst[0] = func_8001D768(SX(q0[i * 3]), SX(r0[t = j * 3]), w);
            dst[1] = func_8001D768(SX(q1[i * 3]), NX(r1[t]), w);
            dst[2] = func_8001D768(SX(q2[i * 3]), NX(r2[t]), w);
            dst += 4;
        }
        } break;
    case 3: {
        D_800FB480[0] = -(*(s16 *)(p + 0) * iw + *(s16 *)(arg1 + 0) * w) >> 4;
        D_800FB480[1] = (*(s16 *)(p + 2) * iw + *(s16 *)(arg1 + 2) * w) >> 4;
        D_800FB480[2] = (*(s16 *)(p + 4) * iw + *(s16 *)(arg1 + 4) * w) >> 4;
        a = ang - SX(arg1[6]);
        D_800FB4B0[0] = rsin(a) * (s8)arg1[7];
        D_800FB4B0[1] = rcos_v3(a) * (s8)arg1[7];
        a = ang - SX(arg1[8]);
        D_800FB4B0[2] = rsin(a) * (s8)arg1[9];
        D_800FB4B0[3] = rcos_v3(a) * (s8)arg1[9];
        for (i = 0; i < 15; i++) {
            u8 *q0 = p + 0xB; u8 *q1 = p + 0xC; u8 *q2 = p + 0xD; u8 *r0 = arg1 + 0xB; u8 *r1 = arg1 + 0xC; u8 *r2 = arg1 + 0xD; s32 t;
            j = D_800D0A70[i];
            dst[0] = func_8001D768(SX(q0[t = j * 3]), SX(r0[t]), w);
            dst[1] = -func_8001D768(SX(q1[t]), SX(r1[t]), w);
            dst[2] = -func_8001D768(SX(q2[t]), SX(r2[t]), w);
            dst += 4;
        }
        } break;
    }
    dst = &D_800FA660[arg2][0][0];
    v = D_800FB128[arg2];
    v[0] = (v[0] + D_800FB480[0]) >> 1;
    v[1] = (v[1] + D_800FB480[1]) >> 1;
    v[2] = (v[2] + D_800FB480[2]) >> 1;
    v2 = D_800FB298[arg2];
    if (arg0[0x70] & 0x10) {
        if (!(arg0[0x70] & 0x20)) {
            D_800FB408[8][1] = D_800FA660[arg2][8][1] = SX(arg1[0x24]);
            D_800FB408[8][2] = D_800FA660[arg2][8][2] = SX(arg1[0x25]);
        } else {
            D_800FB408[8][1] = D_800FA660[arg2][8][1] = -SX(arg1[0x24]);
            D_800FB408[8][2] = D_800FA660[arg2][8][2] = -SX(arg1[0x25]);
        }
        D_800FB408[8][0] = D_800FA660[arg2][8][0] = SX(arg1[0x23]);
    }
    v2[0] = (v2[0] + D_800FB4B0[0]) >> 1;
    v2[1] = (v2[1] + D_800FB4B0[1]) >> 1;
    v2[2] = (v2[2] + D_800FB4B0[2]) >> 1;
    v2[3] = (v2[3] + D_800FB4B0[3]) >> 1;
    if (D_800FBE4D > 0) {
        for (i = 0; i < 15; i++) {
            dst[0] = func_8004CA70(dst[0], src[0]);
            dst[1] = func_8004CA70(dst[1], src[1]);
            dst[2] = func_8004CA70(dst[2], src[2]);
            src += 4;
            dst += 4;
        }
    } else {
        for (i = 0; i < 15; i++) {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            src += 4;
            dst += 4;
        }
    }
}
