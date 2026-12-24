/* shotfx_ball_sparkcloud_draw - Draws, each frame, a cloud of sparkles that appear at random around the ball, sink towards the ground while brightening and then fading, and says when the last one has gone. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u32 length; u32 org; u32 offset; u32 point; u32 tag; } GsOT;
typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;
typedef struct { u32 a[5]; } SpriteFrame;
typedef struct { s16 x, y, z; } Scr;
typedef struct { u16 start; u16 len; u16 spr1; u16 spr2; } Ent8;
typedef struct {
    s16 x, y, z;
    s16 rot;
    u16 cnt;
    u8 bright;
    u8 on;
    s8 vel;
    u8 pad;
} Part;
typedef struct {
    GsSPRITE *spr;
    MATRIX *m0;
    MATRIX *m1;
    MATRIX base;
    Part part[30];
    u16 time;
    u8 num;
    u8 done;
} Fx;
typedef struct { u8 pad0[0x18]; s32 x, y, z; } Obj;

extern Ent8 D_800D4914[];
extern SpriteFrame D_800D5CC8[];
extern SpriteFrame D_800D5FFC[];
extern Obj D_800F9428;
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;
extern s32 D_800E9628;
extern GsOT D_800ECE48[];

void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
void fx_sprite_from_def();
u32 rand_byte();
void shotfx_sparkcloud_spawn();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);

s32 shotfx_ball_sparkcloud_draw(Fx *arg0, u8 arg1, u8 arg2) {
    GsSPRITE spr1;
    GsSPRITE spr2;
    VECTOR v;
    MATRIX mat;
    Scr c;
    VECTOR out;
    Scr scr;
    Ent8 *e;
    s32 i;
    s32 j;
    u8 n;
    Part *p;
    Obj *o;

    e = &D_800D4914[arg1];
    o = &D_800F9428;
    fx_sprite_from_def(&spr1, D_800D5FFC, arg2);
    if (arg0->time < e->start + e->len) {
        if (arg0->time < e->start) {
            fx_timer_tick(&arg0->time, arg2);
            return 0;
        }
        c.x = o->x >> 12;
        c.y = -o->z >> 12;
        c.z = o->y >> 12;
        if (special_fx_is_frozen(arg2) == 0 && arg0->num + 1 < 30) {
            n = rand_byte() % 3;
            if (arg0->time == e->start && n == 0) {
                n = 1;
            }
            for (i = 0; i < n; i++) {
                if (arg0->num + 1 < 30) {
                    for (j = 0; j < 30; j++) {
                        if (arg0->part[j].on == 0) {
                            shotfx_sparkcloud_spawn(&arg0->part[j], &c);
                            arg0->num++;
                            break;
                        }
                    }
                } else {
                    break;
                }
            }
        }
    }
    fx_sprite_from_def(&spr1, &D_800D5CC8[e->spr1], arg2);
    spr1.scalex = spr1.scaley = 0x400;
    spr1.rotate = 0;
    fx_sprite_from_def(&spr2, &D_800D5CC8[e->spr2], arg2);
    spr2.scalex = spr2.scaley = 0x400;
    spr2.rotate = 0;
    arg0->done = 0;
    if (special_fx_is_frozen(arg2) == 0) {
        arg0->done = 1;
    }
    *arg0->m1 = D_800FBE18;
    for (i = 0, p = arg0->part; i < 30; i++, p++) {
        if (p->on != 0) {
            arg0->done = 0;
            v.vx = p->x;
            v.vy = p->y + p->cnt * 10;
            if (v.vy > 0) {
                v.vy = 0;
            }
            v.vz = p->z;
            *arg0->m0 = arg0->base;
            matrix_set_translation(arg0->m0, &v);
            matrix_compose_gte(arg0->m1, arg0->m0, arg0->m0);
            matrix_position_get(arg0->m0, &out);
            point_project_to_screen(&out, &scr, D_800F0FA8);
            if ((scr.z >> 5) > 0) {
                p->rot = (p->bright << 10) / 255;
                for (j = 0; j < 2; j++) {
                    if (j == 0) {
                        *arg0->spr = spr1;
                    } else {
                        *arg0->spr = spr2;
                    }
                    arg0->spr->x = scr.x;
                    arg0->spr->y = scr.y;
                    arg0->spr->r = p->bright * 255 >> 8;
                    arg0->spr->g = p->bright * 255 >> 8;
                    arg0->spr->b = p->bright * 255 >> 8;
                    GsSortSprite_v3(arg0->spr, &D_800ECE48[D_800E9628], scr.z >> 5);
                }
            }
            if (special_fx_is_frozen(arg2) == 0) {
                s32 d = p->vel;
                if (d > 0) {
                    if (d * p->cnt >= 0x100) {
                        p->bright = 255;
                        p->vel = -d;
                    } else {
                        p->bright = d * p->cnt;
                    }
                } else {
                    if (-d >= p->bright) {
                        p->bright = 0;
                        p->on = 0;
                        arg0->num--;
                    } else {
                        p->bright += p->vel;
                    }
                }
            }
            fx_timer_tick(&p->cnt, arg2);
        }
    }
    if (arg0->done != 0) {
        return 1;
    }
    fx_timer_tick(&arg0->time, arg2);
    return 0;
}
