/* special_fx_14_setup - Prepares the pieces of the on-screen effect of special-shot kind 14 (shots 0x2A-0x2C, owned by teams 10, 27 and 34) for one team. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct {
    void *p0[9];          /* 0x00 */
    u8 pad24[0x2A8 - 0x24];
    void *p2A8[3];        /* 0x2A8 */
    u8 pad2B4[4];
    void *p2B8;           /* 0x2B8 */
    u8 pad2BC[0x2EC - 0x2BC];
    void *p2EC[2];        /* 0x2EC */
    u8 pad2F4[0x80C - 0x2F4];
    u16 id;               /* 0x80C */
} Work;

typedef struct { u8 pad[2]; u8 a; u8 b; u8 c; } Cfg;

extern void shotfx_spark_stream_init(Work *, u16, u8, u8);
extern void fx14_flipbook_init(void *, u16, u8, u8);
extern void shotfx_ground_ring_init(void *, u16, u8, u8);

void special_fx_14_setup(Work *w, Cfg *c, s32 id, u8 mode)
{
    w->id = id;
    w->p0[0] = (void *)0x1F800000;
    w->p0[1] = (void *)0x1F800024;
    w->p0[2] = (void *)0x1F800044;
    w->p0[3] = (void *)0x1F800064;
    w->p0[4] = (void *)0x1F800084;
    w->p0[5] = (void *)0x1F8000A4;
    w->p0[6] = (void *)0x1F8000C4;
    w->p0[7] = (void *)0x1F8000E4;
    w->p0[8] = (void *)0x1F8000F4;
    w->p2A8[0] = (void *)0x1F800100;
    w->p2A8[1] = (void *)0x1F800120;
    w->p2A8[2] = (void *)0x1F800140;
    w->p2B8 = (void *)0x1F800150;
    w->p2EC[0] = (void *)0x1F80015C;
    w->p2EC[1] = (void *)0x1F80017C;
    shotfx_spark_stream_init(w, w->id, c->a, mode);
    fx14_flipbook_init(w->p2A8, w->id, c->b, mode);
    shotfx_ground_ring_init(w->p2EC, w->id, c->c, mode);
}
