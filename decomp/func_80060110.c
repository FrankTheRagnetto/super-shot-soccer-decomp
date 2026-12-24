/* shotfx_debris_burst_draw - Draws, each frame, the 15 small flying bits that spring out from one spot, slowing down and shrinking as they go, and says when all have played. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: The label `L:`, the third parameter narrowed to 8 bits just below it (`s32 arg2_` and `arg2 = arg2_;`), the empty `do { } while (0);`, and near the end the never-true `if (arg2 & 0x100) { tp = (u16 *)&&L; }` that takes the address of the label.
   Why: Without them 246 of the 253 words come out identical: the first instructions and the register saves come out in another order. The original order needs gcc to see a break in the code right there, and only a label that something still points to gives one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct {
    u32 length; u32 org; u32 offset; u32 point; u32 tag;
} GsOT;
typedef struct {
    u32 attribute; s16 x, y; u16 w, h; u16 tpage; u8 u, v; s16 cx, cy;
    u8 r, g, b; u8 pad; s16 mx, my; s16 scalex, scaley; s32 rotate;
} GsSPRITE;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 x, y, z; } Scr;
typedef struct { u8 pad[6]; u8 anim; u8 pad7; } Ent;
typedef struct { u8 n; u8 pad; u8 dur[6]; u16 frame[1]; } Anim;
typedef struct { s16 r, ang; } RA;
typedef struct { u16 t; u8 frame, nframes, done, pad; } AS;
typedef struct {
    GsSPRITE *spr;
    MATRIX *m;
    RA rp[15];
    u16 speed[15];
    u16 delay[15];
    AS a[15];
    u16 padDA;
    s32 px, py, pz;
    u16 timer;
} W;
extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
extern Ent D_800D48D0[];
extern u8 D_800D5CC8[][0x14];
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
void fx_sprite_from_def();
Anim *sprite_anim_get(unsigned int);
void memset();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
int rcos_v3();
int rsin();
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);

s32 shotfx_debris_burst_draw(W *w, s32 id, s32 arg2_)
{
    VECTOR d;
    Scr s;
    VECTOR v;
    VECTOR out;
    Anim *desc;
    s32 i;
    s32 ret;
    s32 sg;
    s32 z;
    s32 p; u8 arg2;

    p = id & 0xFF;
    p <<= 3;
    p += (s32)D_800D48D0;
L:  arg2 = arg2_;
    ret = (s32)sprite_anim_get(((Ent *)p)->anim); do { } while (0); desc = (Anim *)ret; i = 0;    ret = 0;
    memset(w->m, 0, 0x20);
    v.vx = w->px >> 12;
    v.vy = -w->pz >> 12;
    v.vz = w->py >> 12;
    matrix_set_translation(w->m, &v);
    matrix_compose_gte(&D_800FBE18, w->m, w->m);
    p = (s32)&out;
    matrix_position_get(w->m, p);
    point_project_to_screen(p, &s, D_800F0FA8);
    {
    u16 *tp = &w->timer;
    for (; i < 15; i++) {
        if (w->a[i].done == 0) {
            fx_sprite_from_def(w->spr, D_800D5CC8[desc->frame[w->a[i].frame]], arg2);
            if (special_fx_is_frozen(arg2) == 0) {
                w->a[i].t++;
                if (w->a[i].t >= desc->dur[w->a[i].frame]) {
                    w->a[i].t = 0;
                    w->a[i].frame++;
                    if (w->a[i].frame >= w->a[i].nframes) {
                        w->a[i].done = 1;
                    }
                }
            }
            ret = 1;
            if (w->delay[i] <= w->timer) {
                if ((s.z >> 5) - 1 > 0) {
                    d.vx = rcos_v3(w->rp[i].ang) * w->rp[i].r;
                    d.vy = rsin(w->rp[i].ang) * w->rp[i].r;
                    w->spr->x = s.x + d.vx / s.z;
                    w->spr->y = s.y + d.vy / s.z;
                    w->spr->scalex = w->spr->scaley = 0x190000 / (s.z >> 5) * (0x78 - w->rp[i].r) / 0x78;
                    w->spr->r = w->spr->g = w->spr->b = 0x80;
                    w->spr->rotate = 0x1000;
                    GsSortSprite_v3(w->spr, &D_800ECE48[D_800E9628], (s.z >> 5) - 1);
                }
                if (special_fx_is_frozen(arg2) == 0) {
                    w->rp[i].r += w->speed[i];
                    z = w->speed[i] * 9; sg = z >> 31; w->speed[i] = z / 10 + sg;
                }
            }
        }
    }
    /* never true (arg2 is 8 bits wide), leaves no code: it only keeps label L alive inside gcc,
       which is what puts the first two instructions and the register saves in the original order */
    if (arg2 & 0x100) { tp = (u16 *)&&L; }
    fx_timer_tick(tp, arg2);
    }
    return ret ^ 1;
}
