/* formation_targets_set_mirrored - Same as the other formation routine but for the team playing towards the opposite goal: every place is turned around. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8 pad02[0x98 - 0x02];
    s32 target_x;
    s32 target_y;
    u8 padA0[0xCA - 0xA0];
    u8 formation;
    s8 unkCB;
    u8 padCC[0x100 - 0xCC];
} Obj;

typedef struct Zone { s8 x0, x1, y0, y1, ox0, ox1, oy0, oy1; } Zone;

void player_target_follow_ball(void *);
s32 pitch_clamp_x(s32, s32);
s32 pitch_clamp_y(s32, s32);
int fixed_mul();
int fixed_div();

extern Obj D_800F7D28[24];
typedef struct Off { s32 x, y; } Off;
extern Off D_800E9668[];

void formation_targets_set_mirrored(s32 arg0, s32 arg1, Zone *arg2, u8 arg3) {
    Obj *p;
    u16 i;
    u16 k;
    s32 j;

    p = (Obj *)((arg3 << 8) + (u32)D_800F7D28);
    for (i = 0; i < 11; p++, i++) {
        if (!(p->flags & 0x8000)) continue;
        if (p->formation >= 0x3E) {
        Zone *e;
        s32 x, c, d, e5, y, e6, e4, e7, a, b;
        k = i;
        if (p->formation >= 0x3F && p->formation < 0x55) k = p->formation - 0x3F;
        x = arg0;
        y = arg1;
        e = (Zone *)((k << 3) + (u32)arg2);
        b = -e->x0 << 18;
        a = -e->x1 << 18;
        d = -e->y0 << 18;
        c = -e->y1 << 18;
        e5 = e->ox0 << 18;
        e4 = e->ox1 << 18;
        e7 = e->oy0 << 18;
        e6 = e->oy1 << 18;
        if (a < x) x = a;
        else if (x < b) x = b;
        if (arg1 < c) y = c;
        else if (d < arg1) y = d;
        x = fixed_mul(fixed_div(x - b, a - b), e5 - e4) - e5;
        j = arg3 + i;
        if (i != 0) x = pitch_clamp_x(x, -D_800E9668[j].x);
        p->target_x = x;
        p->target_y = pitch_clamp_y(fixed_mul(fixed_div(y - c, d - c), e6 - e7) - e6, -D_800E9668[j].y);
        if (p->formation >= 0x55) {
            Zone *e;
            u8 w;
            s32 v;
            x = arg0;
            y = arg1;
            k = p->formation - 0x55;
            e = (Zone *)((k << 3) + (u32)arg2);
            b = -e->x0 << 18;
            a = -e->x1 << 18;
            d = -e->y0 << 18;
            c = -e->y1 << 18;
            e5 = e->ox0 << 18;
            e4 = e->ox1 << 18;
            e7 = e->oy0 << 18;
            e6 = e->oy1 << 18;
            if (a < x) x = a;
            else if (x < b) x = b;
            if (arg1 < c) y = c;
            else if (d < arg1) y = d;
            x = fixed_mul(fixed_div(x - b, a - b), e5 - e4) - e5;
            y = fixed_mul(fixed_div(y - c, d - c), e6 - e7) - e6;
            c = *(u8 *)&p->unkCB;
            c <<= 4;
            v = x;
            x = p->unkCB;
            w = -x;
            d = fixed_mul(v, c);
            p->target_x = d + fixed_mul(p->target_x, w << 4);
            d = fixed_mul(y, c);
            p->target_y = d + fixed_mul(p->target_y, w << 4);
        }
        } else if (p->formation < 2) {
            player_target_follow_ball(p);
        }
    }
}
