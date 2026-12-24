/* players_pose_build - Each frame works out the position of every joint of each player's body from his current animation, filling in between stored poses and mirroring left and right when needed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z, pad; } Vec;
typedef struct { s16 x, y, z; s8 a, len, b, len2; u8 padA; s8 rot[15][3]; } Key;
typedef struct { u8 pad0[0xA]; u16 unk0A; u8 padC[0x70 - 0xC]; u8 unk70; u8 pad71; union { u16 h; u8 b[2]; } u72; u8 pad74[5]; u8 unk79; u8 pad7A[0x88 - 0x7A]; Key *keys; u8 pad8C[0x100 - 0x8C]; } Obj;
extern Obj D_800F7D28[];
extern u8 D_800FA490[];
extern s16 D_800FA660[][15][4];
extern Vec D_800FB128[];
extern s32 D_800FB298[][4];
extern u8 D_800D0A70[];
extern u16 D_800FB4F2;
s16 angle_midpoint(s16, s16);
void pose_blend_step(Obj *, Key *, u8);
int rsin();
int rcos_v3();

void players_pose_build(void) {
    Vec *t;
    Obj *o;
    s32 i;
    Key *k;
    s16 (*p)[4];
    s32 *r;
    s16 base;
    s16 a1, a2;
    s32 j;
    s32 n;

    for (t = D_800FB128, o = D_800F7D28, i = 0; i < 23; t++, o++, i++) {
        if (D_800FA490[i] != 3) {
            k = o->keys;
            k += o->u72.b[1] >> 1;
            if (o->unk79 != 0) {
                pose_blend_step(o, k, i);
                continue;
            }
            base = o->unk0A - D_800FB4F2;
            p = D_800FA660[i];
            r = D_800FB298[i];
            if (o->u72.h & 0x100) {
                if (!(o->unk70 & 0x20)) {
                a1 = base + (k->a << 4);
                a2 = base + (k->b << 4);
                for (j = 0; j < 15; j++, p++) {
                    (*p)[0] = k->rot[j][0] << 4;
                    (*p)[1] = k->rot[j][1] << 4;
                    (*p)[2] = k->rot[j][2] << 4;
                }
                t->x = k->x;
                } else {
                a1 = base - (k->a << 4);
                a2 = base - (k->b << 4);
                for (j = 0; j < 15; j++, p++) {
                    n = D_800D0A70[j];
                    (*p)[0] = k->rot[n][0] << 4;
                    (*p)[1] = -(k->rot[n][1] << 4);
                    (*p)[2] = -(k->rot[n][2] << 4);
                }
                t->x = -k->x;
                }
                t->y = k->y;
                t->z = k->z;
            } else {
                if (!(o->unk70 & 0x20)) {
                a1 = base + (k->a << 4);
                a2 = base + (k->b << 4);
                for (j = 0; j < 15; j++, p++) {
                    (*p)[0] = angle_midpoint((*p)[0], k->rot[j][0] << 4);
                    (*p)[1] = angle_midpoint((*p)[1], k->rot[j][1] << 4);
                    (*p)[2] = angle_midpoint((*p)[2], k->rot[j][2] << 4);
                }
                t->x = (t->x + k->x) >> 1;
                } else {
                a1 = base - (k->a << 4);
                a2 = base - (k->b << 4);
                for (j = 0; j < 15; j++, p++) {
                    n = D_800D0A70[j];
                    (*p)[0] = angle_midpoint((*p)[0], k->rot[n][0] << 4);
                    (*p)[1] = angle_midpoint((*p)[1], -(k->rot[n][1] << 4));
                    (*p)[2] = angle_midpoint((*p)[2], -(k->rot[n][2] << 4));
                }
                t->x = (t->x - k->x) >> 1;
                }
                t->y = (t->y + k->y) >> 1;
                t->z = (t->z + k->z) >> 1;
            }
            r[0] = rsin(a1) * k->len;
            r[1] = rcos_v3(a1) * k->len;
            r[2] = rsin(a2) * k->len2;
            r[3] = rcos_v3(a2) * k->len2;
        } else {
            k = o->keys;
            k += o->u72.b[1] >> 1;
            D_800FA660[i][0][0] = k->rot[0][0] << 4;
            if (!(o->unk70 & 0x20)) {
                D_800FA660[i][0][1] = k->rot[0][1] << 4;
                D_800FA660[i][0][2] = k->rot[0][2] << 4;
                t->x = k->x;
            } else {
                D_800FA660[i][0][1] = -(k->rot[0][1] << 4);
                D_800FA660[i][0][2] = -(k->rot[0][2] << 4);
                t->x = -k->x;
            }
            t->y = k->y;
            t->z = k->z;
        }
    }
}
