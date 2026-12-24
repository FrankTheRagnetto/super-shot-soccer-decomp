/* ai_dribble_direction - Chooses which way a computer player with the ball runs: his team's planned direction, bent aside when an opponent is in front of him and turned back in near the edges of the pitch. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u8  pad00[0x18];
    s32 x;
    s32 y;
    s32 z;
} Obj;

u8 player_attack_dir(short);
int angle_midpoint();
u16 angle_diff(s16, s16);
s32 opponents_block_direction(u8, s16, s16, u32);

extern u8 D_800F9530[];
extern u32 D_800E9780[];
extern u16 D_800F9560[];
extern u16 D_800D1670[];

s16 ai_dribble_direction(Obj *p, u8 id, s16 ang) {
    u8 flag;
    u16 f;
    u16 i;
    u16 start;
    u16 best;
    s32 t;
    s32 k;

    flag = player_attack_dir(id);
    if (flag == 0) {
        ang = -ang;
    }
    f = p->y < -0xEEECCE;
    if (p->y > 0xEEECCE) {
        f |= 2;
    }
    if (p->x > 0x18CCCCE) {
        f |= 4;
    }
    if (p->x < -0x18CCCCE) {
        f |= 8;
    }
    if (f == 0) {
        if (id < 11) {
            start = 12;
        } else {
            start = 1;
        }
        best = 0x1F;
        for (i = start; i < start + 10; i++) {
            if (D_800F9530[i] == 1 && D_800E9780[i] < 0x718E4
                && (s16)angle_diff(ang, D_800F9560[i]) >= 0x38F) {
                best = i;
            }
        }
        if (best != 0x1F) {
            k = ((D_800F9560[best] - ang) & 0xFFF) >> 9;
            t = D_800D1670[k];
            ang = ang + t;
        }
    } else {
        switch (f) {
        case 1:
            if (flag == 0) {
                if (ang < 0x471) {
                    ang = 0x471;
                }
                if (opponents_block_direction(id, ang, 0x155, 0x28D71) == 0) {
                    ang = ang + 0x200;
                }
            } else {
                if (ang > 0xC71) {
                    ang = 0xC71;
                }
                if (opponents_block_direction(id, ang, 0x155, 0x28D71) == 0) {
                    ang = ang - 0x200;
                }
            }
            break;
        case 2:
            if (flag == 0) {
                if (ang > 0x471) {
                    ang = 0x471;
                }
                if (opponents_block_direction(id, ang, 0x155, 0x28D71) == 0) {
                    ang = ang - 0x200;
                }
            } else {
                if (ang < 0xC71) {
                    ang = 0xC71;
                }
                if (opponents_block_direction(id, ang, 0x155, 0x28D71) == 0) {
                    ang = ang + 0x200;
                }
            }
            break;
        case 4:
            if (ang > 0x800) {
                if (ang > 0xC00) {
                    ang = 0x71;
                } else {
                    ang = 0x78E;
                }
                if (opponents_block_direction(id, ang, 0x155, 0x28D71) == 0) {
                    ang = angle_midpoint(ang, 0x400);
                }
            }
            break;
        case 8:
            if (ang < 0x800) {
                if (ang < 0x400) {
                    ang = 0xF8E;
                } else {
                    ang = 0x871;
                }
                if (opponents_block_direction(id, ang, 0x155, 0x28D71) == 0) {
                    ang = angle_midpoint(ang, 0xC00);
                }
            }
            break;
        case 5:
            if (ang < 0x400 || ang > 0x800) {
                ang = 0x400;
                if (opponents_block_direction(id, ang, 0x155, 0x28D71) == 0) {
                    ang = 0x800;
                }
            }
            break;
        case 9:
            if (ang < 0x800 || ang > 0xC00) {
                ang = 0xC00;
                if (opponents_block_direction(id, ang, 0x155, 0x28D71) == 0) {
                    ang = 0x800;
                }
            }
            break;
        case 6:
            if (ang > 0x400) {
                ang = opponents_block_direction(id, 0x400, 0x155, 0x28D71) ? 0x400 : 0;
            }
            break;
        case 10:
            if (ang < 0xC00) {
                ang = 0xC00;
                if (opponents_block_direction(id, ang, 0x155, 0x28D71) == 0) {
                    ang = 0;
                }
            }
            break;
        }
    }
    return ang;
}
