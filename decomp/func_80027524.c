/* team_positions_update_play - During open play follows the ball carrier or the ball's target, switches both teams to a new shape when the ball enters another zone of the pitch, and updates every player's planned position. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj { u16 flags; u8 pad02[0x16]; s32 x; s32 y; u8 pad20[0x8C - 0x20]; s32 unk8C; s32 unk90; u8 pad94[0x100 - 0x94]; } Obj;
typedef struct { u8 a; u8 b; u8 pad[2]; s32 c; } Side;
typedef struct { s32 a; s32 b; } Pair;
extern Obj D_800F7D28[24];
extern u16 D_800F0E94, D_800F1016, D_800F1072;
extern u8 D_800FB608, D_800FB609, D_800F7C70, D_800F0F42, D_800E974C, D_800E974D, D_800F0FA7;
extern Side D_800FB5A8, D_800FB5D8;
extern s32 D_800F7C68[2];
extern Pair *D_800FB60C, *D_800FB610;
extern s32 *D_800FB5A0, *D_800FB5A4, *D_800FB61C, *D_800FB620;
extern u32 D_800FB614, D_800FB618;
extern s32 D_800FC230, D_800FC250;
void team_ai_plan_reset(void *, u8, s8, s8);
void formation_script_run();
void formation_targets_set();
void formation_targets_set_mirrored();
s32 formation_zone_update_fwd(s32, s32);
s32 formation_zone_update_rev(s32, s32);

void team_positions_update_play(u8 arg0) {
    s32 ok;

    if (D_800FB608 != D_800F7C70) {
        D_800FB608 = D_800F7C70;
        D_800FB609 = 1;
    }
    if (arg0 == 0) {
        ok = 1;
        if (D_800F0F42 < 0x17) {
            if (D_800E974C == D_800F0F42) {
                if (D_800F7D28[D_800E974C].flags & 0x400) {
                    ok = 0;
                }
            }
            if (D_800E974D == D_800F0F42) {
                if (D_800F7D28[D_800E974D].flags & 0x400) {
                    ok = 0;
                }
            }
        }
        if (!ok) {
            return;
        }
        D_800F7C68[0] = D_800F7D28[D_800F0F42].x;
        D_800F7C68[1] = D_800F7D28[D_800F0F42].y;
    } else {
        D_800F7C68[0] = D_800F7D28[23].unk8C;
        D_800F7C68[1] = D_800F7D28[23].unk90;
    }
    if (D_800F7C70 == 0) {
        if (D_800F0FA7 == 0) {
            if (formation_zone_update_fwd(D_800F7C68[0], D_800F7C68[1]) == 1) {
                D_800FB5D8.a = 1;
                D_800FB5A8.a = 1;
                D_800FB5A8.b = 0;
                D_800FB5D8.b = 0;
                D_800F1016 = D_800F0E94;
                D_800F1072 = 0x27 - D_800F0E94;
                D_800FB5D8.c = D_800FB60C[D_800F1016].a;
                D_800FB5A8.c = D_800FB610[D_800F1072].b;
                team_ai_plan_reset(&D_800FC230, 1, 1, 0);
                team_ai_plan_reset(&D_800FC250, 12, 0, 0);
            }
            formation_script_run(&D_800FB5D8, 0, 0, D_800FB614, &D_800FC230);
            formation_script_run(&D_800FB5A8, 1, 11, D_800FB618, &D_800FC250);
            formation_targets_set(D_800F7C68[0], D_800F7C68[1], *D_800FB5A0, 0);
            formation_targets_set_mirrored(D_800F7C68[0], D_800F7C68[1], *D_800FB620, 11);
        } else {
            if (formation_zone_update_rev(D_800F7C68[0], D_800F7C68[1]) == 1) {
                D_800FB5D8.a = 1;
                D_800FB5A8.a = 1;
                D_800FB5A8.b = 0;
                D_800FB5D8.b = 0;
                D_800F1016 = D_800F0E94;
                D_800F1072 = 0x27 - D_800F0E94;
                D_800FB5D8.c = D_800FB60C[D_800F1016].a;
                D_800FB5A8.c = D_800FB610[D_800F1072].b;
                team_ai_plan_reset(&D_800FC230, 1, 1, 0);
                team_ai_plan_reset(&D_800FC250, 12, 0, 0);
            }
            formation_script_run(&D_800FB5D8, 1, 0, D_800FB614, &D_800FC230);
            formation_script_run(&D_800FB5A8, 0, 11, D_800FB618, &D_800FC250);
            formation_targets_set_mirrored(D_800F7C68[0], D_800F7C68[1], *D_800FB5A0, 0);
            formation_targets_set(D_800F7C68[0], D_800F7C68[1], *D_800FB620, 11);
        }
    } else {
        if (D_800F0FA7 == 0) {
            if (formation_zone_update_rev(D_800F7C68[0], D_800F7C68[1]) == 1) {
                D_800FB5D8.a = 1;
                D_800FB5A8.a = 1;
                D_800FB5A8.b = 0;
                D_800FB5D8.b = 0;
                D_800F1072 = D_800F0E94;
                D_800F1016 = 0x27 - D_800F0E94;
                D_800FB5D8.c = D_800FB610[D_800F1072].a;
                D_800FB5A8.c = D_800FB60C[D_800F1016].b;
                team_ai_plan_reset(&D_800FC250, 12, 1, 0);
                team_ai_plan_reset(&D_800FC230, 1, 0, 0);
            }
            formation_script_run(&D_800FB5D8, 1, 11, D_800FB618, &D_800FC250);
            formation_script_run(&D_800FB5A8, 0, 0, D_800FB614, &D_800FC230);
            formation_targets_set_mirrored(D_800F7C68[0], D_800F7C68[1], *D_800FB5A4, 11);
            formation_targets_set(D_800F7C68[0], D_800F7C68[1], *D_800FB61C, 0);
        } else {
            if (formation_zone_update_fwd(D_800F7C68[0], D_800F7C68[1]) == 1) {
                D_800FB5D8.a = 1;
                D_800FB5A8.a = 1;
                D_800FB5A8.b = 0;
                D_800FB5D8.b = 0;
                D_800F1072 = D_800F0E94;
                D_800F1016 = 0x27 - D_800F0E94;
                D_800FB5D8.c = D_800FB610[D_800F1072].a;
                D_800FB5A8.c = D_800FB60C[D_800F1016].b;
                team_ai_plan_reset(&D_800FC250, 12, 1, 0);
                team_ai_plan_reset(&D_800FC230, 1, 0, 0);
            }
            formation_script_run(&D_800FB5D8, 0, 11, D_800FB618, &D_800FC250);
            formation_script_run(&D_800FB5A8, 1, 0, D_800FB614, &D_800FC230);
            formation_targets_set(D_800F7C68[0], D_800F7C68[1], *D_800FB5A4, 11);
            formation_targets_set_mirrored(D_800F7C68[0], D_800F7C68[1], *D_800FB61C, 0);
        }
    }
}
