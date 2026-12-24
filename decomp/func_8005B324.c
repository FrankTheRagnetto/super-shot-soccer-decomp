/* fx_sprite3d_init - Sets up an effect sprite that starts from the camera's point of view, picking its picture for the home or away team. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u8 pad[0x10]; u8 unk10; u8 pad11[3]; } Ent14;
typedef struct { u8 pad[0xC]; RECT rects[1]; } Res;
typedef struct { int pad[6]; int unk18; int unk1C; int unk20; } Cam;
typedef struct {
    u8 pad0[0xC];
    int unkC; int unk10; int unk14; int unk18; int unk1C; int unk20; int unk24; int unk28;
    s16 unk2C; s16 unk2E; s16 unk30; s16 pad32;
    RECT rect;
    s16 unk3C; s16 unk3E; u16 unk40; u8 unk42;
} Obj;
extern Ent14 D_800D4600[]; extern Cam D_800F9428;
Res *fx_anim_record_get(u8);

void fx_sprite3d_init(Obj *arg0, u16 arg1, u8 arg2, u8 arg3) {
    RECT r;
    Res *res;
    int a, b, c;
    Ent14 *e;
    s16 x;
    e = &D_800D4600[arg2];
    res = fx_anim_record_get(e->unk10);
    arg0->unkC = D_800F9428.unk18 >> 12;
    arg0->unk10 = -D_800F9428.unk20 >> 12;
    arg0->unk14 = D_800F9428.unk1C >> 12;
    arg0->unk1C = arg0->unkC;
    arg0->unk20 = arg0->unk10;
    arg0->unk24 = arg0->unk14;
    arg0->unk28 = arg0->unk18;
    if (arg3 == 1) { r.x = 0x300; r.y = 0x100; } else { r.x = 0x340; r.y = 0x100; }
    arg0->unk40 = arg1;
    r.h = 0;
    r.w = 0;
    arg0->unk42 = 0;
    arg0->rect = res->rects[arg0->unk40];
    arg0->unk3E = 0;
    arg0->unk3C = 0;
    arg0->unk2C = 0;
    arg0->unk2E = 0;
    arg0->unk30 = 0;
    { RECT *p = &r; arg0->rect.x += p->x;
    arg0->rect.y += p->y; }
}
