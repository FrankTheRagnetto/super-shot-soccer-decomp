/* player_best_to_control - Picks the team's best placed player to take control of: close to the ball and well lined up with it and the goal, also counting the direction held on the controller. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    u8  pad20[0x100 - 0x20];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern s8 D_800F955C;
extern s8 D_800F955D;
extern u16 D_800F77BC[];
extern s32 D_800E9780[];
extern s16 D_800F9560[];
u8 player_attack_dir(short);
s16 pad_direction_world(u16);
u16 angle_diff(s16, s16);
s32 player_selectable(void *);
int ratan2_v4();
int SquareRoot0_v3();

u8 player_best_to_control(u8 arg0, u8 arg1, s8 arg2) {
    s32 mode;
    u32 min;
    u8 i;
    u8 best;
    s8 pad;
    s32 v;
    u16 t;
    s16 ang;
    s16 ang2;
    s32 sq;
    u32 d;
    u32 dist;

    min = -1;
    best = arg1;
    mode = arg2;
    if (D_800F0F42 != 0x17) {
        if (player_attack_dir(arg0) == 0) {
            v = D_800F7D28[23].x - 0x1C00000;
        } else {
            v = D_800F7D28[23].x + 0x1C00000;
        }
        ang = ratan2_v4(v, D_800F7D28[23].y);
        ang += 0x800;
        if (arg0 < 11) {
            pad = D_800F955C;
        } else {
            pad = D_800F955D;
        }
        t = D_800F77BC[pad] & 0xF000;
        if (pad != -1 && t) {
            ang2 = pad_direction_world(pad);
            for (i = arg0; i < arg0 + 10; i++) {
                if (i != arg1 && player_selectable(&D_800F7D28[i]) == 0) {
                    sq = SquareRoot0_v3(D_800E9780[i]);
                    d = angle_diff(ang, D_800F9560[i]);
                    if (d > 0x400) {
                        d *= 2;
                    }
                    dist = sq * (d + 0x100);
                    dist += sq * (angle_diff(ang2, D_800F9560[i]) + 0x600);
                    if (dist < min) {
                        min = dist;
                        best = i;
                    }
                }
            }
            sq = SquareRoot0_v3(D_800E9780[arg1]);
            dist = sq * (angle_diff(ang, D_800F9560[arg1]) + 0x100);
            dist += sq * (angle_diff(ang2, D_800F9560[arg1]) + 0x600);
        } else {
            for (i = arg0; i < arg0 + 10; i++) {
                if (i != arg1 && player_selectable(&D_800F7D28[i]) == 0) {
                    sq = SquareRoot0_v3(D_800E9780[i]);
                    d = angle_diff(ang, D_800F9560[i]) + 0x100;
                    if (d > 0x400) {
                        d *= 2;
                    }
                    dist = sq * d;
                    if (dist < min) {
                        min = dist;
                        best = i;
                    }
                }
            }
            sq = SquareRoot0_v3(D_800E9780[arg1]);
            dist = sq * (angle_diff(ang, D_800F9560[arg1]) + 0x100);
        }
    } else {
        ang = (D_800F7D28[23].heading + 0x800) & 0xFFF;
        for (i = arg0; i < arg0 + 10; i++) {
            if (i != arg1 && player_selectable(&D_800F7D28[i]) == 0) {
                sq = SquareRoot0_v3(D_800E9780[i]);
                d = angle_diff(ang, D_800F9560[i]) + 0x100;
                dist = sq * d;
                if (dist < min) {
                    min = dist;
                    best = i;
                }
            }
        }
        sq = SquareRoot0_v3(D_800E9780[arg1]);
        dist = sq * (angle_diff(ang, D_800F9560[arg1]) + 0x100);
    }
    if (mode == 1) {
        min >>= 4;
        dist >>= 4;
        dist = dist * 12 >> 4;
        if (dist < min) {
            best = arg1;
        }
    }
    return best;
}
