/* shotfx_fullscreen_flash_draw - Draws, each frame, the full-screen picture flash of the team-spirit special move (kind 32), which starts bright and fades to black in about 13 frames, and says when it is over. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct { unsigned addr : 24; unsigned len : 8; u8 r0, g0, b0, code; } P_TAG;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

typedef struct {
    u32 unk0;
    POLY_FT4 poly[2];
    u16 unk54;
    u8 unk56;
    u8 unk57;
    u8 unk58;
} Work;

typedef struct { u32 unk0; POLY_FT4 p; } Slot;
typedef struct { u16 time; u16 pad; } Step;

extern Step D_800D47B4[];
extern s32 D_800E9628;
extern u8 D_800ECE78[][0x2000];

int special_fx_is_frozen(u8);
void fx_timer_tick(u16 *, u8);

s32 shotfx_fullscreen_flash_draw(Work *arg0, u8 arg1, u8 arg2) {
    u8 unused[16];
    u32 *ot;
    u16 t;
    s32 c;
    Slot *q;
    Step *lim = &D_800D47B4[arg1];

    if (arg0->unk56 != 0) {
        return 1;
    }
    if (arg0->unk54 < lim->time) {
        fx_timer_tick(&arg0->unk54, arg2);
        return 0;
    }
    t = arg0->unk54 - lim->time;
    ot = (u32 *)D_800ECE78[D_800E9628];
    if (special_fx_is_frozen(arg2) == 0) {
        switch (arg0->unk57) {
        case 1:
            c = t * 20;
            if (c < 0xFF) {
                arg0->unk58 = ~c;
            } else {
                arg0->unk58 = 0;
                arg0->unk56 = 1;
                arg0->unk57++;
            }
            break;
        case 2:
            return 1;
        }
    }
    q = (Slot *)((u8 *)arg0 + D_800E9628 * sizeof(POLY_FT4));
    q->p.x0 = -192; q->p.y0 = -120;
    q->p.x1 = -192; q->p.y1 = 120;
    q->p.x2 = 192; q->p.y2 = -120;
    q->p.x3 = 192; q->p.y3 = 120;
    q->p.r0 = q->p.g0 = q->p.b0 = arg0->unk58;
    ((P_TAG *)&arg0->poly[D_800E9628])->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)&arg0->poly[D_800E9628];
    fx_timer_tick(&arg0->unk54, arg2);
    return 0;
}
