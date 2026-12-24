/* shotfx_pass_target_lines_draw - Draws, each frame, a mark of two coloured lines on the pitch that glides quickly from the player doing the special pass (kind 8) to the team-mate who will receive it and then stays on him, and says when it is finished. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u32 length; u32 org; u32 offset; u32 point; u32 tag; } GsOT;
typedef struct { u32 attribute; s16 x0, y0, x1, y1; u8 r, g, b, pad; } GsLINE;
typedef struct { s16 x, y, z; } Scr;
typedef struct { s32 x, y, z; } Pos;
typedef struct { s32 x, z; } Pos2;
typedef struct { Pos p[13]; } Pts;
typedef struct {
    GsLINE *ln[2];
    MATRIX *m;
    u8 pad0C[0x14 - 0x0C];
    s32 bx, by, bz;
    s32 cx, cy, cz;
    u16 timer;
    u8 obj;
} W;
typedef struct {
    u16 a, b, c;
    u8 scale;
    u8 pad7[3];
    u8 r, g, b2;
    u8 padD;
} E;
typedef struct {
    u8 pad0[0x18];
    s32 x;
    s32 y;
    u8 pad20[0x100 - 0x20];
} Obj;

extern Pts D_80010E58;
extern E D_800D48E8[];
extern Obj D_800F7D28[];
extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
extern s32 D_800E9628;
extern GsOT D_800ECE48[];

void special_pass_receiver_pos(void *);
void fx_timer_tick(u16 *, u8);
s32 screen_line_visible(u16 *);
void memset();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
void GsSortLine(GsLINE *, GsOT *, u16);

s32 shotfx_pass_target_lines_draw(W *w, u8 id, u8 arg2) {
    Pos tgt;
    Pos2 pos;
    Pos v;
    Scr scr[9];
    VECTOR out;
    Pts pts;
    Obj *o;
    E *e;
    s32 px, pz;
    s32 i;
    s32 n;
    s32 z;

    pts = D_80010E58;
    o = &D_800F7D28[w->obj];
    e = &D_800D48E8[id];
    special_pass_receiver_pos(&pos);
    w->by = 0;
    px = pos.x >> 12;
    pz = pos.z >> 12;
    w->bx = px;
    w->bz = pz;
    tgt.y = 0;
    tgt.x = o->x >> 12;
    tgt.z = o->y >> 12;
    if (w->timer >= e->a + e->b + e->c) {
        return 1;
    }
    if (e->a + e->b < w->timer) {
        w->cx = px;
        w->cy = 0;
        w->cz = pz;
        for (i = 0; i < 2; i++) {
            w->ln[i]->r = e->r;
            w->ln[i]->g = e->g;
            w->ln[i]->b = e->b2;
        }
    } else if (e->a < w->timer) {
        n = (u16)(w->timer - e->a);
        w->cx = tgt.x - px;
        w->cy = 0;
        w->cz = tgt.z - pz;
        for (i = 0; i < n; i++) {
            w->cx = w->cx * 6 / 10;
            w->cy = w->cy * 6 / 10;
            w->cz = w->cz * 6 / 10;
        }
        w->cx += w->bx;
        w->cy += w->by;
        w->cz += w->bz;
    } else {
        fx_timer_tick(&w->timer, arg2);
        return 0;
    }
    for (i = 0; i < 5; i++) {
        v.x = w->cx + pts.p[i].x * e->scale;
        v.y = w->cy + pts.p[i].y * e->scale;
        v.z = w->cz + pts.p[i].z * e->scale;
        memset(w->m, 0, 0x20);
        matrix_set_translation(w->m, &v);
        matrix_compose_gte(&D_800FBE18, w->m, w->m);
        matrix_position_get(w->m, &out);
        point_project_to_screen(&out, &scr[i], D_800F0FA8);
    }
    for (i = 0; i < 2; i++) {
        if (screen_line_visible((u16 *)&scr[i * 2 + 1])) {
            w->ln[i]->x0 = scr[i * 2 + 1].x;
            w->ln[i]->y0 = scr[i * 2 + 1].y;
            w->ln[i]->x1 = scr[i * 2 + 2].x;
            w->ln[i]->y1 = scr[i * 2 + 2].y;
            w->ln[i]->attribute = 0;
            z = (scr[i * 2 + 1].z + scr[i * 2 + 2].z) >> 5;
            if (z >= 0) {
                GsSortLine(w->ln[i], &D_800ECE48[D_800E9628], z);
            }
        }
    }
    fx_timer_tick(&w->timer, arg2);
    return 0;
}
