/* foul_spot_set_unused - Would place the ball on the penalty spot if it is inside the attacked penalty area and remember that spot for the restart, otherwise remember where the ball is; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj { u8 pad[0x18]; s32 x; s32 y; u8 pad2[0x100 - 0x20]; } Obj;
extern s32 D_800F78D8[2];
extern Obj D_800F7D28[24];
s32 ball_in_attacked_box(u16);
s32 player_attack_dir(u16);
s32 ratan2_v4(s32, s32);
s32 rsin(s32);
s32 rcos_v3(s32);
void ball_trail_reset();

s32 foul_spot_set_unused(u16 arg0)
{
    s32 x;
    s32 y;
    s16 a;

    if (ball_in_attacked_box(arg0) == 1) {
        if (player_attack_dir(arg0) == 0) {
            x = -0x1592C5A;
        } else {
            x = 0x1592C5A;
        }
        D_800F78D8[0] = x;
        D_800F7D28[23].x = x;
        D_800F78D8[1] = 0;
        D_800F7D28[23].y = 0;
        ball_trail_reset();
        return 0;
    }
    if (player_attack_dir(arg0) == 0) {
        a = ratan2_v4(D_800F7D28[23].x + 0x1C00000, D_800F7D28[23].y);
        x = D_800F7D28[23].x + rsin(a) * 0xFFF;
        y = D_800F7D28[23].y + rcos_v3(a) * 0xFFF;
        if (x < -0x1C00000) {
            x = -0x1C00000;
        }
    } else {
        a = ratan2_v4(D_800F7D28[23].x - 0x1C00000, D_800F7D28[23].y);
        x = D_800F7D28[23].x + rsin(a) * 0xFFF;
        y = D_800F7D28[23].y + rcos_v3(a) * 0xFFF;
        if (x > 0x1C00000) {
            x = 0x1C00000;
        }
    }
    ball_trail_reset();
    D_800F78D8[0] = D_800F7D28[23].x;
    D_800F78D8[1] = D_800F7D28[23].y;
    return 0x80;
}
