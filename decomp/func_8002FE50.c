/* controlled_move_without_ball - While the player in control does not have the ball, picks every moment the right movement (stand, jog, run, dash, turn) from the pad direction, the dash button and his current speed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_800F9458;
extern s32 D_800F9558;
extern u8 D_800F0F42;
extern u32 D_800E9780[];
extern s16 D_800F9560[];
extern char D_800103C8[];
typedef void (*PFN)(void *, u8);
extern PFN D_800D14C4[];
extern PFN D_800D1504[];
extern PFN D_800D1514[];
void obj_anim_change();
s32 player_run_speed_level(void *);
s32 angle_gap_band(void *, s16, s16);
u32 obj_dist2_to_point(void *, s32, s32);
u16 angle_diff(s16, s16);
void task_sleep();
void FntPrint_v5();

typedef struct {
    u16 flags;  /* 0x00 */
    u8 b2;      /* 0x02 */
    u8 b3;      /* 0x03 */
    u8 pad4[2];
    u16 h6;     /* 0x06 */
    u8 pad8[2];
    s16 hA;     /* 0x0A */
    u8 padC[0x24];
    s32 w30;    /* 0x30 */
    s32 w34;    /* 0x34 */
    u8 pad38[0x48];
    s16 h80;    /* 0x80 */
    u8 pad82[0x47];
    u8 bC9;     /* 0xC9 */
    u8 padCA[0xE];
    s32 wD8;    /* 0xD8 */
    s32 wDC;    /* 0xDC */
} Obj;

void controlled_move_without_ball(Obj *p, u8 id)
{
    s32 s;
    s32 v;
    u16 j;
    u8 i;

    while (p->b3 == 8 && D_800F0F42 != id) {
        s = p->bC9;
        if (p->flags & 0x1000) {
            if (obj_dist2_to_point(p, p->wD8, p->wDC) < 0xB64 && D_800F9458 > 0x14000 && D_800E9780[id] > 0x111110) {
                s = 4;
            }
        }
        switch (s) {
        case 0:
            s = player_run_speed_level(p);
            {
                PFN fn = D_800D1514[s];
                fn(p, id);
            }
            break;
        case 1:
            s = player_run_speed_level(p);
            {
                PFN fn = D_800D14C4[(s << 2) | angle_gap_band(p, p->h80, p->hA)];
                fn(p, id);
            }
            break;
        case 2:
            s = angle_gap_band(p, p->h80, p->hA);
            {
                PFN fn = D_800D1504[s];
                fn(p, id);
            }
            break;
        case 4:
            p->w34 = 0;
            p->w30 = 0;
            p->h6 = D_800F9560[id];
            v = (s16)angle_diff(p->hA, D_800F9560[id]);
            v = v / 8;
            obj_anim_change(p, id, 0, 0x100, v, 0);
            for (j = 0; j < 8 && p->b2 == p->b3; j++) {
                task_sleep(1);
            }
            break;
        default:
            for (i = 0; i < 0x1E; i++) {
                FntPrint_v5(D_800F9558, D_800103C8);
                task_sleep(1);
            }
            break;
        }
    }
}
