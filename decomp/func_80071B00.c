/* sprite_anim_frame_pick - Would choose which picture of a timed flip-book sprite animation to show at a given moment (looping if allowed), but nothing in the game calls it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct SpriteFrame {
    u32 attribute;
    u16 w, h;
    u16 clut_x, clut_y;
    u16 mx, my;
    u8 u, v;
    u8 pad12[2];
} SpriteFrame;

typedef struct {
    u8 count;
    u8 flag;
    u8 weight[6];
    u16 frame[1];
} Anim;

extern SpriteFrame D_800D5CC8[];
extern Anim *sprite_anim_get(u16);

int sprite_anim_frame_pick(SpriteFrame *out, u16 n, u16 id)
{
    Anim *a;
    u16 sum;
    s32 i;
    u16 r;

    a = sprite_anim_get(id);
    sum = 0;
    for (i = 0; i < a->count; i++) {
        sum += a->weight[i];
    }
    if (sum < n && a->flag == 0) {
        return 0;
    }
    r = n % sum;
    for (i = 0; i < a->count; i++) {
        if (r <= a->weight[i]) {
            *out = D_800D5CC8[a->frame[i]];
            return 1;
        }
        r -= a->weight[i];
    }
    return 0;
}

int sprite_anim_stub_zero(void)
{
    return 0;
}
