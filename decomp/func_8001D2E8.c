/* players_pose_build_replay - Works out the joints of the 22 players' bodies while the match is frozen or an action replay is running, using the animation and frame recorded for each player. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[0xA]; u16 unk0A; u8 padC[0x6E - 0xC]; u16 unk6E; u8 pad70[3]; u8 unk73;
    u8 pad74[5]; u8 unk79; u8 pad7A[0x100 - 0x7A];
} Obj;
typedef struct { s32 x, y, z, pad; } Vec;
typedef struct { s16 x, y, z; s8 a, len, b, len2; u8 padA; s8 rot[15][3]; } Key;
typedef struct { s16 n; Key k[1]; } Anim;
extern Obj D_800F7D28[];
extern u8 D_800FA490[];
extern u8 *D_800F9528;
extern s16 D_800FA660[][15][4];
extern s16 D_800FA6A0[][15][4];
extern Vec D_800FB128[];
extern s32 D_800FB298[][4];
extern u16 D_800FB4F2;
extern u8 D_800D0A70[];
s16 angle_midpoint(s16, s16);
void replay_pose_blend_step(Obj *, Key *, u8);
int rsin();
int rcos_v3();

void players_pose_build_replay(void) {
    Obj *o;
    s32 i;
    Key *k;
    s16 (*p)[4];
    Vec *t;
    s16 base;
    s16 a1, a2;
    s32 *r;
    s32 j;
    s32 n;
    s32 off;
    Anim *an;
    u8 *q;

    for (o = D_800F7D28, i = 0; i < 22; o++, i++) {
        if (D_800FA490[i] == 3) {
            continue;
        }
        off = ((s32 *)D_800F9528)[o->unk6E >> 1];
        q = D_800F9528 + off;
        k = (Key *)(q + 2);
        k += o->unk73 >> 1;
        if (o->unk79 != 0) {
            replay_pose_blend_step(o, k, i);
            continue;
        }
        base = o->unk0A - D_800FB4F2;
        p = D_800FA660[i];
        t = &D_800FB128[i];
        r = D_800FB298[i];
        if (!(o->unk6E & 1)) {
            a1 = base + (k->a << 4);
            a2 = base + (k->b << 4);
            for (j = 0; j < 15; j++, p++) {
                (*p)[0] = angle_midpoint((*p)[0], k->rot[j][0] << 4);
                (*p)[1] = angle_midpoint((*p)[1], k->rot[j][1] << 4);
                (*p)[2] = angle_midpoint((*p)[2], k->rot[j][2] << 4);
            }
            p = D_800FA6A0[i];
            (*p)[0] = k->rot[8][0] << 4;
            (*p)[1] = k->rot[8][1] << 4;
            (*p)[2] = k->rot[8][2] << 4;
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
            p = D_800FA6A0[i];
            (*p)[0] = k->rot[8][0] << 4;
            (*p)[1] = -(k->rot[8][1] << 4);
            (*p)[2] = -(k->rot[8][2] << 4);
            t->x = (t->x - k->x) >> 1;
        }
        t->y = (t->y + k->y) >> 1;
        t->z = (t->z + k->z) >> 1;
        r[0] = rsin(a1) * k->len;
        r[1] = rcos_v3(a1) * k->len;
        r[2] = rsin(a2) * k->len2;
        r[3] = rcos_v3(a2) * k->len2;
    }
}
