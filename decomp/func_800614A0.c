/* shotfx_particles_draw - Draws, each frame, up to 30 small animated pictures popping up along the edges of a patch of pitch during special move kind 24 (the wall), and says when its time is over. */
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
typedef struct { u16 a, b; u8 pad4[0x12]; u8 anim; u8 pad17; } Ent;
typedef struct { u8 n; u8 pad; u8 dur[6]; u16 frame[1]; } Anim;
typedef struct {
    u16 timer;
    u8 frame;
    u8 nframes;
    u8 pad4[2];
    s16 x, y, z;
    u8 active;
    u8 padD;
} Part;
typedef struct {
    MATRIX *m;
    s32 pad4;
    VECTOR *v;
    GsSPRITE *spr;
    Part p[34];
    u16 pad1EC;
    u16 timer;
    u8 started;
    u8 count;
} W;
extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
extern Ent D_800D49B4[];
extern u8 D_800D5CC8[][0x14];
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
void func_8005982C(u16 *, u8);
s32 func_800598AC(u8);
void func_80059E9C();
void func_80061B70(void *, u8);
void func_80061D90(void *);
Anim *func_80071C7C(unsigned int);
u8 func_80074FF8(void);
void func_80061888();
void func_800A0F88();
void func_80075EBC();
void func_80075F1C();
void func_80075DB8();
void func_80075E38();
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);

s32 func_800614A0(W *w, u8 id, u8 arg2)
{
    VECTOR out;
    s32 pad[2];
    Scr s;
    Ent *e;
    Anim *desc;
    Part *p;
    u16 *t;
    s32 i, j, k;
    s32 r;

    e = &D_800D49B4[id];
    desc = func_80071C7C(e->anim);
    if (w->timer >= e->a + e->b) {
        return 1;
    }
    if (e->a < w->timer) {
        if (w->started == 0) {
            func_80061B70(w, id);
            func_80061D90(w);
            w->started = 1;
        }
        r = func_800598AC(arg2);
        t = &w->timer;
        if (r == 0) {
            func_80074FF8();
            i = 0;
            do {
                if (w->count + 1 >= 30) {
                    break;
                }
                for (j = 0; j < 30; j++) {
                    if (w->p[j].active == 0) {
                        func_80061888(&w->p[j], w);
                        w->p[j].nframes = desc->n;
                        w->count++;
                        break;
                    }
                }
                i++;
            } while (i < 30);
        }
    } else {
        func_8005982C(&w->timer, arg2);
        return 0;
    }
    {
        for (i = 0, p = w->p; i < 30; i++, p++) {
            if (p->active != 0) {
                w->v->vx = p->x;
                w->v->vy = p->y;
                w->v->vz = p->z;
                func_800A0F88(w->m, 0, 0x20);
                for (j = 0; j < 3; j++) {
                    w->m->m[j][j] = 0x1000;
                }
                func_80075EBC(w->m, w->v);
                func_80075F1C(&D_800FBE18, w->m, w->m);
                func_80075DB8(w->m, &out);
                func_80075E38(&out, &s, D_800F0FA8);
                func_80059E9C(w->spr, D_800D5CC8[desc->frame[p->frame]], arg2);
                w->spr->x = s.x;
                w->spr->y = s.y;
                w->spr->rotate = 0;
                if ((s.z >> 5) - 1 > 0) {
                    w->spr->scalex = 0x4000000 / s.z;
                    w->spr->scaley = 0x4000000 / s.z;
                    w->spr->r = w->spr->g = w->spr->b = 0x60;
                    GsSortSprite_v3(w->spr, &D_800ECE48[D_800E9628], (s.z >> 5) - 1);
                }
                func_8005982C(&p->timer, arg2);
                if (func_800598AC(arg2) == 0 && desc->dur[p->frame] < p->timer) {
                    p->timer = 0;
                    p->frame++;
                    if (p->frame >= p->nframes) {
                        p->active = 0;
                    }
                }
            }
        }
    }
    func_8005982C(t, arg2);
    return 0;
}
