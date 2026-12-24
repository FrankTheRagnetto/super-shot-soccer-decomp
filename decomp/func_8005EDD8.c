/* shotfx_ball_light_rays_draw - Draws, each frame, the 14 light rays that shoot out from the ball on the screen, each one growing, turning, holding and fading, and says when the burst is over. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;
typedef struct { u32 addr : 24; u32 len : 8; u8 r0, g0, b0, code; } P_TAG;
typedef struct {
    u32 addr : 24; u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
} POLY_FT3;
typedef struct { u16 start; u16 len; u16 frame; s16 h; u8 b8; u8 b9; } SprDef;
typedef struct { u16 start; u16 len; u16 frame; u16 spin; s16 ang; } Ray;
typedef struct { u16 x, y, z; } Pos;
typedef struct { s16 vx, vy, vz; } SV;
typedef struct {
    POLY_FT3 poly[2][14];
    s16 unk380[14];
    u16 unk39C[14];
    u16 unk3B8[14];
    u8 unk3D4[14];
    u8 unk3E2[14];
    u16 unk3F0;
} Work;
extern SprDef D_800D466C[];
extern Ray D_800D46D0[];
extern s32 D_800E9628;
extern u32 D_800ECE78[][0x800];
extern u16 D_800FC404[];
u16 *object_screen_pos_get();
void fx_timer_tick();
int special_fx_is_frozen();
int screen_tri_visible();
int rcos_v3();
int rsin();
#define addPrim(ot, p) \
    ((P_TAG *)(p))->addr = ((P_TAG *)(ot))->addr, ((P_TAG *)(ot))->addr = (u32)(p)
#define P (&arg0->poly[D_800E9628][i])

s32 shotfx_ball_light_rays_draw(Work *arg0, u8 arg1, u8 arg2) {
    SV v[3];
    s32 pad;
    u16 pos[3];
    SprDef *d;
    u32 *ot;
    u16 *src;
    s32 i;

    d = &D_800D466C[arg1];
    ot = D_800ECE78[D_800E9628];
    if (arg0->unk3F0 >= d->len + d->start) {
        return 1;
    }
    if (arg0->unk3F0 < d->start) {
        fx_timer_tick(&arg0->unk3F0, arg2);
        return 0;
    }
    if (d->b9 != 0) {
        for (i = 0; i < 3; i++) {
            pos[i] = D_800FC404[i];
        }
    } else {
        src = object_screen_pos_get(0x17);
        for (i = 0; i < 3; i++) {
            pos[i] = src[i];
        }
    }
    for (i = 0; i < 14; i++) {
        if (special_fx_is_frozen(arg2) == 0) {
            if (arg0->unk3E2[i] == 0) {
                if (D_800D46D0[i].start == arg0->unk3B8[i]) {
                    arg0->unk3E2[i] = 1;
                }
            } else if (arg0->unk3E2[i] == 1) {
                if (arg0->unk3B8[i] * 10 > 0xB0) {
                    arg0->unk3D4[i] = 0xB0;
                    arg0->unk3E2[i] = 3;
                } else {
                    arg0->unk3D4[i] = arg0->unk3B8[i] * 10;
                }
                arg0->unk39C[i] = arg0->unk3B8[i] * 0x333 + 0x4CC;
            } else if (arg0->unk3E2[i] == 2) {
                if (arg0->unk3D4[i] < 10) {
                    arg0->unk3D4[i] = 0;
                    arg0->unk3E2[i] = 0;
                    arg0->unk3B8[i] = 0;
                    arg0->unk380[i] += 0x400;
                } else {
                    arg0->unk3D4[i] -= 10;
                }
                arg0->unk39C[i] -= 0x333;
            } else if (arg0->unk3E2[i] == 3) {
                if (D_800D46D0[i].start + D_800D46D0[i].len + 10 == arg0->unk3B8[i]) {
                    arg0->unk3E2[i] = 2;
                }
            }
            arg0->unk380[i] += D_800D46D0[i].spin;
        }
        if (arg0->unk3E2[i] != 0) {
            v[0].vx = pos[0] + ((s32)((u32)(arg0->unk39C[i] * 25) >> 11) * rcos_v3(arg0->unk380[i] + D_800D46D0[i].ang) >> 12);
            v[0].vy = pos[1] + ((s32)((u32)(arg0->unk39C[i] * 25) >> 11) * rsin(arg0->unk380[i] + D_800D46D0[i].ang) >> 12);
            v[1].vx = pos[0] + ((s32)((u32)(arg0->unk39C[i] * 25) >> 11) * rcos_v3(arg0->unk380[i] - D_800D46D0[i].ang) >> 12);
            v[1].vy = pos[1] + ((s32)((u32)(arg0->unk39C[i] * 25) >> 11) * rsin(arg0->unk380[i] - D_800D46D0[i].ang) >> 12);
            v[2].vx = pos[0];
            v[2].vy = pos[1];
            if (screen_tri_visible(v) != 0) {
                arg0->poly[D_800E9628][i].x0 = v[0].vx, arg0->poly[D_800E9628][i].y0 = v[0].vy, arg0->poly[D_800E9628][i].x1 = v[1].vx, arg0->poly[D_800E9628][i].y1 = v[1].vy, arg0->poly[D_800E9628][i].x2 = v[2].vx, arg0->poly[D_800E9628][i].y2 = v[2].vy;
                arg0->poly[D_800E9628][i].r0 = arg0->unk3D4[i];
                arg0->poly[D_800E9628][i].g0 = arg0->unk3D4[i];
                arg0->poly[D_800E9628][i].b0 = arg0->unk3D4[i];
                addPrim(ot, P);
            }
        }
        fx_timer_tick(&arg0->unk3B8[i], arg2);
    }
    fx_timer_tick(&arg0->unk3F0, arg2);
    return 0;
}
