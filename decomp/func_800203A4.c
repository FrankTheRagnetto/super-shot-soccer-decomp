/* player_looks_undo - Before line-up changes are applied, puts every player's body and head back to the standard skin-and-hair colour slot so new colours can be assigned. */
typedef unsigned char u8; typedef int s32;
typedef struct Obj { u8 pad00[0x68]; u8 b68; u8 pad69[0x100 - 0x69]; } Obj;
typedef struct { u8 b[0x18]; } Spr;
typedef struct { Spr h[1]; Spr b[113]; Spr a[24*15]; } Sprs;
extern Sprs D_800E9978;
extern Obj D_800F7D28[24];
extern void model_clut_replace(Spr *, s32, s32);

void player_looks_undo(void)
{
    s32 i;
    s32 v;

    v = ((D_800F7D28[0].b68 + 400) << 6) | 0x1B;
    model_clut_replace(&D_800E9978.a[0 * 15 + 0], v, 0x641B);
    model_clut_replace(&D_800E9978.b[0], v, 0x641B);
    for (i = 1; i < 11; i++) {
        v = ((D_800F7D28[i].b68 + 400) << 6) | 0x1B;
        model_clut_replace(&D_800E9978.a[i * 15 + 1], v, 0x641B);
        model_clut_replace(&D_800E9978.b[i], v, 0x641B);
    }
    model_clut_replace(&D_800E9978.a[11 * 15 + 0], ((D_800F7D28[11].b68 + 400) << 6) | 0x1B, 0x641B);
    for (i = 12; i < 22; i++) {
        v = ((D_800F7D28[i].b68 + 400) << 6) | 0x1B;
        model_clut_replace(&D_800E9978.a[i * 15 + 1], v, 0x641B);
        model_clut_replace(&D_800E9978.b[i], v, 0x641B);
    }
}
