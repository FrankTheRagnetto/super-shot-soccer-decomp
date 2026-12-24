/* player_looks_setup - Gives every player his own look: loads the 12 skin-and-hair colour sets, colours each player's body and head with his own, and puts the shirt numbers on. */
typedef unsigned char u8; typedef short s16; typedef unsigned int u32; typedef int s32;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct Obj { u8 pad00[0x68]; u8 unk68; u8 unk69; u8 pad6A[0x100 - 0x6A]; } Obj;
typedef struct { u8 b[0x18]; } Spr;
typedef struct { Spr h[1]; Spr b[113]; Spr a[24*15]; } Sprs;
extern RECT D_80010054;
extern u8 D_800D0A80[];
extern Sprs D_800E9978;
extern Obj D_800F7D28[];
void shadow_setup_default();
void LoadImage();
int shirt_number_poly_find();
void model_clut_replace();
void shirt_number_set();

void player_looks_setup(void) {
    RECT rect = D_80010054;
    s32 i;
    s32 tp;
    s32 col;
    Obj *o;
    Obj *p;

    shadow_setup_default();
    for (i = 0; i < 12u; i++) {
        LoadImage(&rect, D_800D0A80 + i * 0x20);
        rect.y++;
        col = D_800F7D28[i].unk68;
    }
    tp = shirt_number_poly_find(&D_800E9978.a[0 * 15 + 1], 0xC5);
    o = D_800F7D28;
    col = ((o[0].unk68 + 400) << 6) | 0x1B;
    model_clut_replace(&D_800E9978.a[0 * 15 + 0], 0x641B, col);
    model_clut_replace(&D_800E9978.b[0], 0x641B, col);
    for (i = 1; i < 11; i++) {
        Spr *a = &D_800E9978.a[i * 15];
        shirt_number_set(a + 2, o[i].unk69, 0x6418, tp);
        col = ((o[i].unk68 + 400) << 6) | 0x1B;
        model_clut_replace(a + 1, 0x641B, col);
        model_clut_replace(&D_800E9978.b[i], 0x641B, col);
    }
    p = D_800F7D28;
    col = ((p[11].unk68 + 400) << 6) | 0x1B;
    model_clut_replace(&D_800E9978.a[11 * 15 + 0], 0x641B, col);
    model_clut_replace(&D_800E9978.b[11], 0x641B, col);
    for (i = 12; i < 22; i++) {
        Spr *a = &D_800E9978.a[i * 15];
        shirt_number_set(a + 2, p[i].unk69, 0x6419, tp);
        col = ((p[i].unk68 + 400) << 6) | 0x1B;
        model_clut_replace(a + 1, 0x641B, col);
        model_clut_replace(&D_800E9978.b[i], 0x641B, col);
    }
}
