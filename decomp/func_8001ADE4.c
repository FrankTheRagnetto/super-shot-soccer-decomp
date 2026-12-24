/* player_markers_draw - Each frame draws the markers over the player each human controls and over the team's special-shot star, keeping them at the screen edge when the player is out of view. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 pad2[0x16]; s32 x, y, z; u8 pad24[0xDC]; } Obj;
typedef struct { s16 x, y, z; } P;
extern Obj D_800F7D28[];
extern s8 D_800F955C, D_800F955D;
extern u8 D_800E974C, D_800E974D, D_800F0E9C, D_800F0EE4, D_801028FC;
extern u16 D_80102918;
extern s32 D_800F0FA8;
extern P D_800FB4E0, D_800FB4E8, D_800FB4FC, D_800FB504;
void clamp_screen_point(P *, P *);
s32 obj_dist2_to_point(void *, s32, s32);
void player_marker_sprites_draw();

void player_markers_draw(void)
{
    P a;
    P b;
    Obj *ball = &D_800F7D28[23];
    s32 d;

    if (D_800F955C != -1 && D_800E974C < 23 && !(D_800F7D28[D_800E974C].flags & 0x400)) {
        clamp_screen_point(&D_800FB4FC, &a);
        if (D_800F0E9C != 0x1F && !(D_800F7D28[D_800F0E9C].flags & 0x400)) {
            if (D_800F0E9C == D_800E974C) {
                if (D_80102918 == 0x23 || D_80102918 == 0x24) {
                    if (D_800F0FA8 < D_800FB4FC.z) {
                        player_marker_sprites_draw(0, a.x, a.y, 2);
                    } else {
                        player_marker_sprites_draw(0, 0, 0x48, 2);
                    }
                } else {
                    if (D_800FB4FC.z > 0) {
                        player_marker_sprites_draw(0, a.x, a.y, 2);
                    } else {
                        player_marker_sprites_draw(0, 0, 0x48, 2);
                    }
                }
            } else {
                d = obj_dist2_to_point(ball, D_800F7D28[D_800F0E9C].x, D_800F7D28[D_800F0E9C].y);
                if (D_801028FC != 0 || ((d >> 12) <= 9000 && D_800FB4E0.z >= D_800F0FA8)) {
                    if ((D_80102918 != 0x23 && D_80102918 != 0x24) || (d >> 12) <= 7000) {
                        clamp_screen_point(&D_800FB4E0, &b);
                        if (D_800FB4E0.z > 0) {
                            player_marker_sprites_draw(0, b.x, b.y, 1);
                        } else {
                            player_marker_sprites_draw(0, 0, 0x48, 1);
                        }
                    }
                }
                if (D_80102918 == 0x23 || D_80102918 == 0x24) {
                    if (D_800FB4FC.z > D_800F0FA8) {
                        player_marker_sprites_draw(0, a.x, a.y, 0);
                    } else {
                        player_marker_sprites_draw(0, 0, 0x48, 0);
                    }
                } else {
                    if (D_800FB4FC.z > 0) {
                        player_marker_sprites_draw(0, a.x, a.y, 0);
                    } else {
                        player_marker_sprites_draw(0, 0, 0x48, 0);
                    }
                }
            }
        } else {
            if (D_800FB4FC.z > 0) {
                player_marker_sprites_draw(0, a.x, a.y, 0);
            } else {
                player_marker_sprites_draw(0, 0, 0x48, 0);
            }
        }
    }
    if (D_800F955D != -1 && D_800E974D < 23 && !(D_800F7D28[D_800E974D].flags & 0x400)) {
        clamp_screen_point(&D_800FB504, &a);
        if (D_800F0EE4 != 0x1F && !(D_800F7D28[D_800F0EE4].flags & 0x400)) {
            if (D_800F0EE4 == D_800E974D) {
                if (D_80102918 == 0x23 || D_80102918 == 0x24) {
                    if (D_800F0FA8 < D_800FB504.z) {
                        player_marker_sprites_draw(1, a.x, a.y, 2);
                    } else {
                        player_marker_sprites_draw(1, 0, 0x48, 2);
                    }
                } else {
                    if (D_800FB504.z > 0) {
                        player_marker_sprites_draw(1, a.x, a.y, 2);
                    } else {
                        player_marker_sprites_draw(1, 0, 0x48, 2);
                    }
                }
            } else {
                d = obj_dist2_to_point(ball, D_800F7D28[D_800F0EE4].x, D_800F7D28[D_800F0EE4].y);
                if (D_801028FC != 0 || ((d >> 12) <= 9000 && D_800FB4E8.z >= D_800F0FA8)) {
                    if ((D_80102918 != 0x23 && D_80102918 != 0x24) || (d >> 12) <= 7000) {
                        clamp_screen_point(&D_800FB4E8, &b);
                        if (D_800FB4E8.z > 0) {
                            player_marker_sprites_draw(1, b.x, b.y, 1);
                        } else {
                            player_marker_sprites_draw(1, 0, 0x48, 1);
                        }
                    }
                }
                if (D_80102918 == 0x23 || D_80102918 == 0x24) {
                    if (D_800FB504.z > D_800F0FA8) {
                        player_marker_sprites_draw(1, a.x, a.y, 0);
                    } else {
                        player_marker_sprites_draw(1, 0, 0x48, 0);
                    }
                } else {
                    if (D_800FB504.z > 0) {
                        player_marker_sprites_draw(1, a.x, a.y, 0);
                    } else {
                        player_marker_sprites_draw(1, 0, 0x48, 0);
                    }
                }
            }
        } else {
            if (D_800FB504.z > 0) {
                player_marker_sprites_draw(1, a.x, a.y, 0);
            } else {
                player_marker_sprites_draw(1, 0, 0x48, 0);
            }
        }
    }
}
