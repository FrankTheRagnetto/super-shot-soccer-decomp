/* slide_tackle_contact_step - Each frame of a sliding tackle, checks whether the sliding foot reaches the ball or the opponent: a clean touch pokes the ball away and staggers him, hitting the man knocks him down. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags;
    u8 pad02[2];
    s16 heading;
    u8 pad06[0x18 - 6];
    s32 x;
    s32 y;
    s32 z;
    u8 pad24[0x30 - 0x24];
    s32 speed;
    u8 pad34[0xBD - 0x34];
    u8 unkBD;
    u8 padBE[0xD1 - 0xBE];
    u8 kick;
    u8 padD2[0x100 - 0xD2];
} Obj;

extern Obj D_800F7D28[];
extern s32 D_800FB520[];
extern u8 D_800F0F42[];
extern u8 D_800F0F41[];
extern u32 D_800EC598[][22];
extern u32 D_800E9780[];

void D_80036370();
void player_task_start(void (*)(), Obj *, u8);
void ball_deflect_off_player();
void special_shot_interrupt();
int slide_tackle_fall_roll();
int tackle_foul_roll();
void player_knocked_down_by_tackle();
void player_knocked_over_hit();

s32 slide_tackle_contact_step(Obj *arg0, u8 arg1, u16 arg2, s8 arg3, u8 arg4) {
    s32 bx;
    s32 by;
    s32 dx;
    s32 dy;
    s32 r;

    if (arg4 == 0x17) {
        return 0;
    }
    bx = D_800FB520[0];
    by = D_800FB520[2];
    if (arg3 == 0 && D_800F7D28[23].z < 0x1B4E8) {
        if (D_800F0F42[0] != arg1) {
            dx = (bx - D_800F7D28[23].x) >> 12;
            dy = (by - D_800F7D28[23].y) >> 12;
            if (dx * dx + dy * dy < 0x1210 && arg0->unkBD == 0 && D_800F0F42[0] != 0x17 && arg0->speed > 0xC000 && D_800F0F42[0] != 0 && D_800F0F42[0] != 0xB) {
                D_800F7D28[D_800F0F42[0]].kick = 0x6A;
                player_task_start(D_80036370, &D_800F7D28[D_800F0F42[0]], D_800F0F42[0]);
                ball_deflect_off_player(arg0, arg1, arg0->heading, 0);
                special_shot_interrupt(arg4);
                arg0->unkBD = 2;
            }
        }
    }
    if (!(D_800F7D28[arg4].flags & 0x2000)) {
        if (D_800F7D28[arg4].z < 0x6D3A && D_800EC598[arg1][arg4] <= 0x12320 && D_800F7D28[arg4].unkBD == 0) {
            dx = (bx - D_800F7D28[arg4].x) >> 12;
            dy = (by - D_800F7D28[arg4].y) >> 12;
            if (dx * dx + dy * dy < 0x1210) {
                r = slide_tackle_fall_roll(arg0, arg1, arg4, arg2);
                if (arg3 == 0 && arg4 != D_800F0F41[0] && D_800E9780[arg4] < 0x4840 && D_800F7D28[23].z < 0x28F5C) {
                    ball_deflect_off_player(arg0, arg1, arg0->heading, 0);
                    arg3 = 1;
                    special_shot_interrupt(arg4);
                    arg0->unkBD = 0xF;
                    if (r == 0) {
                        tackle_foul_roll(arg0, arg1, arg4);
                        player_knocked_down_by_tackle(arg1, arg4, arg0->heading, 1, 1);
                        special_shot_interrupt(arg1);
                    } else {
                        if (tackle_foul_roll(arg0, arg1, arg4) != 1 && r == 3) {
                            r = 2;
                        }
                        player_knocked_over_hit(arg1, arg4, arg0->heading, r, 1, 1);
                        special_shot_interrupt(arg1);
                    }
                } else {
                    if (r == 3) {
                        r = 2;
                    }
                    if (r == 0) {
                        player_knocked_down_by_tackle(arg1, arg4, arg0->heading, 1, 1);
                    } else {
                        player_knocked_over_hit(arg1, arg4, arg0->heading, r, 1, 1);
                    }
                }
            }
        }
    }
    return arg3;
}
