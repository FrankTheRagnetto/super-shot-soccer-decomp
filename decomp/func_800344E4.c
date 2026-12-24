/* player_challenge_carrier_task - A defender goes for the ball carrier: he sprints to cut him off (as long as the button is held) and, once close enough, tackles him from the front, the side or behind. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;      /* 0x00 */
    u8 unk2;        /* 0x02 */
    u8 pad3;
    s16 unk4;       /* 0x04 */
    s16 unk6;       /* 0x06 */
    u8 pad8[0x2C - 0x8];
    s32 unk2C;      /* 0x2C */
    u8 pad30[4];
    s32 unk34;      /* 0x34 */
    u8 pad38[4];
    s32 unk3C;      /* 0x3C */
    u8 pad40[0x54 - 0x40];
    s32 unk54;      /* 0x54 */
    u8 pad58[0x6E - 0x58];
    u16 unk6E;      /* 0x6E */
    u8 pad70[0x7E - 0x70];
    s16 unk7E;      /* 0x7E */
    u8 pad80[0x100 - 0x80];
} Obj;

extern u16 D_800E961C[];
extern u32 D_800EC598[][22];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u16 D_800F77BC[];
extern Obj D_800F7D28[];

void player_task_restart(u8);
void tackle_from_side(void *, u8);
void tackle_from_behind(void *, u8);
int player_lunge_tackle();
int tackle_angle_class();
int run_anim_matching_start_frame();
int heading_to_intercept_owner();
int player_anim_start_turned();
int task_sleep();

void player_challenge_carrier_task(Obj *arg0, u8 arg1) {
    s32 r;
    u32 lim;
    s32 i;
    s32 n;
    s32 pad;
    s32 t;
    u16 f;

    r = tackle_angle_class(arg0, arg1);
    switch (r) {
    case 0:
        lim = 0x7A61;
        break;
    case 1:
        lim = 0x2341;
        break;
    case 2:
        lim = 0x4840;
        break;
    }
    if (lim < D_800EC598[arg1][D_800F0EE5]) {
        if ((arg0->unk6E & 0xFFFE) != 0x38) {
            player_anim_start_turned(arg0, arg1, 0x38, 0x180, 0xE3, run_anim_matching_start_frame(arg0, 0));
        } else {
            arg0->unk7E = 0xE3;
        }
        arg0->unk2C = arg0->unk54;
        arg0->unk34 = arg0->unk3C;
        f = arg0->flags;
        if (f & 4) {
            pad = f & 3;
            n = 0xB4;
        } else {
            pad = -1;
            n = 0x1E;
        }
        for (i = 0; i < n; i++) {
            if (pad >= 0 && !(D_800E961C[pad] & D_800F77BC[pad])) {
                goto end;
            }
            if (arg0->unk2 != 0x1B) {
                goto end;
            }
            if (D_800F0EE5 == 0x17) {
                goto end;
            }
            t = heading_to_intercept_owner(arg0, arg1);
            arg0->unk6 = t;
            arg0->unk4 = t;
            r = tackle_angle_class(arg0, arg1);
            switch (r) {
            case 0:
                lim = 0x7A61;
                break;
            case 1:
                lim = 0x2341;
                break;
            case 2:
                lim = 0x4840;
                break;
            }
            if (D_800EC598[arg1][D_800F0EE5] < lim) {
                break;
            }
            task_sleep(1);
        }
    }
    if ((u32)(D_800F7D28[D_800F0F42].unk6E - 0x24) >= 0x4C) {
        r = 0;
    }
    switch (r) {
    case 0:
        player_lunge_tackle(arg0, arg1);
        break;
    case 1:
        tackle_from_side(arg0, arg1);
        break;
    case 2:
        tackle_from_behind(arg0, arg1);
        break;
    }
end:
    player_task_restart(arg1);
}
