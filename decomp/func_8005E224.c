/* shotfx_sprite_trail_init - Gets ready a piece of the kind-4 special effect (Germany, Ireland, Sweden): three flat sparkle pictures that will follow the ball as a trail, starting where the ball is now. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { char d[0x14]; } B;
typedef struct { char pad[6]; u16 idx[3]; u8 xC; u8 xD; } E;
typedef struct { s16 v; s16 pad[3]; } H;

extern B D_800D5CC8[];
extern E D_800D4760[];
typedef struct { char pad[0x1718]; s32 x; s32 y; s32 z; } G;
extern G D_800F7D28;
int fx_sprite_from_def();
int memset();

void shotfx_sprite_trail_init(u8 *arg0, u16 arg1, u8 arg2, u8 arg3) {
    B *t;
    s32 i;
    E *e;
    char *p;
    u16 *q;

    t = D_800D5CC8;
    e = &D_800D4760[arg2];
    *(u16 *)(arg0 + 0x1B0) = arg1;
    *(s8 *)(arg0 + 0x1C8) = 0;
    p = (char *)(arg0 + 0x28);
    q = e->idx;
    for (i = 2; i >= 0; i--) {
        fx_sprite_from_def(p, (B *)(*q * sizeof(B) + (u32)t), arg3);
        p += 0x24;
        q++;
    }
    memset(arg0 + 0x94, 0, 0x20);
    {
        s16 one = 0x1000;
        for (i = 2; i >= 0; i--) {
            ((H *)(arg0 + 0x94))[i].v = one;
        }
    }
    if (e->xC == 0) {
        *(s32 *)(arg0 + 0xB4) = D_800F7D28.x;
        *(s32 *)(arg0 + 0xB8) = -D_800F7D28.z;
        *(s32 *)(arg0 + 0xBC) = D_800F7D28.y;
    }
}
