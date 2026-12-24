/* fx27_stunned_sparks_draw - Draws a flickering picture on the body of every player who is stumbling from the shockwave of special-move kind 27, for as long as at least one is still stumbling. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u16 flags; u8 pad2[0x18 - 2]; s32 x; s32 y; s32 z; u8 pad24[0x6E - 0x24]; u16 unk6E; u8 pad70[0x90]; } Obj;
typedef struct { SVECTOR r; u8 pad[0xF8]; } ObjRot;
typedef struct { SVECTOR v[15]; } Part;
typedef struct { u32 attribute; s16 x, y; u16 w, h; u8 pad[0x10]; s16 scalex, scaley; s32 rotate; } GsSPRITE;
typedef struct { u32 attribute; u16 d[8]; } SpriteFrame;
typedef struct { u32 length, org, offset, point, tag; } GsOT;
typedef struct { u16 frame; u16 pad; } Last;
typedef struct {
    MATRIX *m0; MATRIX *m1; VECTOR *v; void *unkC; MATRIX *m2; GsSPRITE *spr;
    MATRIX mat; Last last[22]; u16 count;
} Work;
typedef struct { u16 f[3]; } Tab;
extern Tab D_800D51FC[];
extern Obj D_800F7D28[];
extern ObjRot D_800F7D30[];
extern VECTOR D_800FB128[];
extern Part D_800FA660[];
extern MATRIX D_800D0CF8[];
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
extern SpriteFrame D_800D5CC8[];
void matrix_set_translation();
void RotMatrixZYX_gte();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
u32 rand_byte();
void fx_sprite_from_def();
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);
void fx_timer_tick();

s32 fx27_stunned_sparks_draw(Work *arg0, u8 arg1, u8 arg2) {
    s32 unused[10];
    s16 pos[22][3];
    s16 out[22][3];
    u8 idx[22];
    Tab *tab;
    SVECTOR *q;
    s32 ret;
    s32 i;
    u8 n;
    u16 r;
    s32 k;

    tab = &D_800D51FC[arg1];
    ret = 1;
    n = 0;
    for (i = 0; i < 22; i++) {
        if ((D_800F7D28[i].flags & 0x8000) && D_800F7D28[i].unk6E == 0xE4) {
            pos[n][0] = D_800F7D28[i].x >> 12;
            pos[n][1] = -D_800F7D28[i].z >> 12;
            pos[n][2] = D_800F7D28[i].y >> 12;
            idx[n] = i;
            n++;
        }
    }
    *arg0->m1 = D_800FBE18;
    for (i = 0; i < n; i++) {
        arg0->v->vx = pos[i][0];
        arg0->v->vy = 0;
        arg0->v->vz = pos[i][2];
        *arg0->m0 = arg0->mat;
        matrix_set_translation(arg0->m0, arg0->v);
        matrix_set_translation(arg0->v, &D_800FB128[idx[i]]);
        RotMatrixZYX_gte(&D_800F7D30[idx[i]].r, arg0->m0);
        k = idx[i]; q = D_800FA660[k].v; RotMatrixZYX_gte(q + 8, arg0->v);
        { MATRIX *mm = D_800D0CF8; k = idx[i]; k <<= 5; mm = (MATRIX *)(k + (u32)mm); matrix_compose_gte(arg0->m0, mm, arg0->m0); }
        matrix_compose_gte(arg0->m0, arg0->v, arg0->m0);
        matrix_compose_gte(arg0->m1, arg0->m0, arg0->m0);
        matrix_position_get(arg0->m0, arg0->m2);
        point_project_to_screen(arg0->m2, out[i], D_800F0FA8);
    }
    for (i = 0; i < n; i++) {
        r = (u8)(rand_byte() % 3);
        if (r == arg0->last[idx[i]].frame) {
            r = (r + 1) % 3;
        }
        fx_sprite_from_def(arg0->spr, &D_800D5CC8[tab->f[r]], arg2);
        if ((out[i][2] >> 4) > 0) {
            arg0->spr->scalex = 0x64000 / (out[i][2] >> 4);
            arg0->spr->scaley = 0x64000 / (out[i][2] >> 4);
        }
        arg0->spr->x = out[i][0];
        arg0->spr->y = out[i][1];
        arg0->spr->rotate = 0;
        if ((out[i][2] >> 5) - 1 > 0) {
            k = D_800E9628;
            GsSortSprite_v3(arg0->spr, &D_800ECE48[k], (out[i][2] >> 5) - 1);
        }
        ret = 0;
        arg0->last[idx[i]].frame = r;
    }
    fx_timer_tick(&arg0->count, arg2);
    return ret;
}
