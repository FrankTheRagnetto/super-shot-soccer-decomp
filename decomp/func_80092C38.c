/* match_scene_script_run - Reads and carries out the script of a match scene step by step: places and turns players, the referee and the ball, starts their moves, aims the camera, plays sounds and music, fades the screen and waits. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32; typedef signed char s8;
typedef struct {
    u16 unk0; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 pad0C[0xC];
    s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34;
    u8 pad38[0x3C]; s16 unk74; u8 pad76[8]; s16 unk7E; u8 pad80[0x80];
} Player;
extern Player D_800F7D28[];
extern u8 *D_8010C784;
extern u8 *D_8010C780;
extern u8 D_8010C788, D_8010C789, D_8010C7AB, D_8010C77A, D_800FA488, D_800FA5F8, D_800FA4A6, D_800F7852;
extern s8 D_800F7C18;
extern s32 D_8010C7AC, D_8010C7B0, D_800F9440;
extern u16 D_800FBE4F, D_8010C778;
void players_reset_for_scene(void); s32 read_be16_signed(u8 *); s16 read_be12(u8 *); s32 read_be32(u8 *);
s32 read_be16(u8 *); s32 scene_actor_activate(s32, s32); s32 scene_nearest_mate_get(s32, s32); s32 scene_actor_resolve(s32, s32);
s16 angle_from_point(Player *, s32, s32); s16 angle_between_objects(Player *, s32); s32 rsin(s32); s32 rcos_v3(s32);
s32 fixed_mul(s32, s32); void ball_hand_holder_set(s32, s32);
void player_anim_start_add_turn(Player *, s32, s32, s32, s32, s32); void scene_camera_follow(s32, s32); void camera_focus_set(s32);
void camera_script_start(u16); void camera_mode_set(s32, s32); void task_pause(s32); void task_resume(s32);
void fade_in_black(s32); void fade_out_black(s32); s32 fade_running_check(void); void task_sleep(s32);
void sfx_play(s32); void music_request_play(s32, s32);

void match_scene_script_run(void) {
    s32 flag;
    s32 a;
    s32 b;
    s32 d;
    s16 ang;
    s32 sav;
    s32 u;
    s32 t;
    s32 w;
    u8 c;
    s32 x;
    u8 c2;

    flag = 0;
    D_800FA488 = 1;
    D_800FA5F8 = 0;
    players_reset_for_scene();
    D_8010C788 = D_8010C789 = 1;
    D_8010C780 = D_8010C784;
    for (;;) {
        switch (*D_8010C784++) {
        case 0:
            a = read_be16_signed(D_8010C784) << 12;
            D_8010C784 += 2;
            b = read_be16_signed(D_8010C784) << 12;
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                a = -a;
                b = -b;
            }
            D_8010C7AC = a;
            D_8010C7B0 = b;
            break;
        case 1:
            a = read_be16_signed(D_8010C784) << 12;
            D_8010C784 += 2;
            b = read_be16_signed(D_8010C784) << 12;
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                a = -a;
                b = -b;
            }
            D_800F7D28[23].unk18 = a;
            D_800F7D28[23].unk1C = b;
            break;
        case 2:
            D_8010C77A = scene_actor_activate(0, *D_8010C784++);
            break;
        case 3:
            D_8010C77A = scene_actor_activate(1, *D_8010C784++);
            break;
        case 4:
            D_8010C77A = scene_nearest_mate_get(0, *D_8010C784++);
            D_800F7D28[D_8010C77A].unk0 = 0x8000;
            break;
        case 5:
            D_8010C77A = scene_nearest_mate_get(1, *D_8010C784++);
            D_800F7D28[D_8010C77A].unk0 = 0x8000;
            break;
        case 6:
            sav = *D_8010C784++;
            D_8010C77A = 0x16;
            scene_actor_activate(0, 0x16);
            D_800FA4A6 = 1;
            break;
        case 7:
            D_8010C77A = scene_actor_resolve(0, *D_8010C784++);
            break;
        case 8:
            D_8010C77A = scene_actor_resolve(1, *D_8010C784++);
            break;
        case 9:
            D_8010C77A = scene_nearest_mate_get(0, *D_8010C784++);
            break;
        case 10:
            D_8010C77A = scene_nearest_mate_get(1, *D_8010C784++);
            break;
        case 11:
            D_8010C77A = 0x16;
            break;
        case 12:
            a = read_be16_signed(D_8010C784) << 12;
            D_8010C784 += 2;
            b = read_be16_signed(D_8010C784) << 12;
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                a = -a;
                b = -b;
            }
            D_800F7D28[D_8010C77A].unk18 = D_8010C7AC + a;
            D_800F7D28[D_8010C77A].unk1C = D_8010C7B0 + b;
            break;
        case 13:
            ang = read_be12(D_8010C784);
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                ang += 0x800;
            }
            D_800F7D28[D_8010C77A].unk4 = D_800F7D28[D_8010C77A].unk6 = D_800F7D28[D_8010C77A].unkA = ang;
            break;
        case 14:
            ang = read_be12(D_8010C784);
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                ang += 0x800;
            }
            D_800F7D28[D_8010C77A].unk4 = ang;
            break;
        case 15:
            ang = read_be12(D_8010C784);
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                ang += 0x800;
            }
            D_800F7D28[D_8010C77A].unk6 = ang;
            break;
        case 16:
            ang = read_be12(D_8010C784);
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                ang = 0;
            }
            D_800F7D28[D_8010C77A].unk4 = ang + D_800F7D28[D_8010C77A].unk4;
            D_800F7D28[D_8010C77A].unk6 = ang + D_800F7D28[D_8010C77A].unk6;
            break;
        case 17:
            w = read_be32(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk30 = w;
            w = read_be32(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk34 = w;
            w = read_be32(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk2C = w;
            break;
        case 18:
            w = read_be32(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk30 = w;
            break;
        case 19:
            w = read_be32(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk34 = w;
            break;
        case 20:
            w = read_be32(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk2C = w;
            break;
        case 21:
            a = read_be16_signed(D_8010C784) << 12;
            D_8010C784 += 2;
            b = read_be16_signed(D_8010C784) << 12;
            D_8010C784 += 2;
            if (D_8010C7AB == 1) {
                a = -a;
                b = -b;
            }
            ang = angle_from_point(&D_800F7D28[D_8010C77A], a, b);
            D_800F7D28[D_8010C77A].unk4 = D_800F7D28[D_8010C77A].unk6 = D_800F7D28[D_8010C77A].unkA = ang;
            break;
        case 22:
            if (D_8010C7AB != 1) {
                a = D_8010C7AC + (read_be16_signed(D_8010C784) << 12);
                D_8010C784 += 2;
                b = D_8010C7B0 + (read_be16_signed(D_8010C784) << 12);
            } else {
                a = D_8010C7AC - (read_be16_signed(D_8010C784) << 12);
                D_8010C784 += 2;
                b = D_8010C7B0 - (read_be16_signed(D_8010C784) << 12);
            }
            D_8010C784 += 2;
            ang = angle_from_point(&D_800F7D28[D_8010C77A], a, b);
            D_800F7D28[D_8010C77A].unk4 = D_800F7D28[D_8010C77A].unk6 = D_800F7D28[D_8010C77A].unkA = ang;
            break;
        case 23:
            if (D_8010C7AB != 1) {
                a = D_8010C7AC + (read_be16_signed(D_8010C784) << 12);
                D_8010C784 += 2;
                b = D_8010C7B0 + (read_be16_signed(D_8010C784) << 12);
            } else {
                a = D_8010C7AC - (read_be16_signed(D_8010C784) << 12);
                D_8010C784 += 2;
                b = D_8010C7B0 - (read_be16_signed(D_8010C784) << 12);
            }
            D_8010C784 += 2;
            d = read_be16_signed(D_8010C784) << 12;
            D_8010C784 += 2;
            ang = angle_from_point(&D_800F7D28[D_8010C77A], a, b);
            D_800F7D28[D_8010C77A].unk18 = a + fixed_mul(rsin(ang), d);
            D_800F7D28[D_8010C77A].unk1C = b + fixed_mul(rcos_v3(ang), d);
            break;
        case 24:
            sav = scene_nearest_mate_get(0, *D_8010C784++);
            ang = angle_between_objects(&D_800F7D28[D_8010C77A], sav);
            D_800F7D28[D_8010C77A].unk4 = D_800F7D28[D_8010C77A].unk6 = D_800F7D28[D_8010C77A].unkA = ang;
            break;
        case 25:
            a = read_be32(D_8010C784);
            D_8010C784 += 4;
            b = read_be32(D_8010C784);
            D_8010C784 += 4;
            D_800F7D28[D_8010C77A].unk24 = a;
            D_800F7D28[D_8010C77A].unk28 = b;
            break;
        case 26:
            ball_hand_holder_set(D_8010C77A, *D_8010C784++);
            break;
        case 27:
            D_800FA5F8 = *D_8010C784++;
            break;
        case 28:
            D_800FA488 = 1;
            break;
        case 29:
            D_800FA488 = 0;
            break;
        case 30:
            w = read_be16(D_8010C784);
            D_8010C784 += 2;
            player_anim_start_add_turn(&D_800F7D28[D_8010C77A], D_8010C77A, w, 0x100, 0xE3, 0);
            break;
        case 31:
            t = read_be16(D_8010C784);
            D_8010C784 += 2;
            u = read_be16(D_8010C784);
            D_8010C784 += 2;
            c = *D_8010C784++ * 2;
            player_anim_start_add_turn(&D_800F7D28[D_8010C77A], D_8010C77A, t, u, 0xE3, c);
            break;
        case 32:
            t = read_be16(D_8010C784);
            D_8010C784 += 2;
            u = read_be16(D_8010C784);
            D_8010C784 += 2;
            w = read_be16_signed(D_8010C784);
            D_8010C784 += 2;
            c = *D_8010C784++ * 2;
            player_anim_start_add_turn(&D_800F7D28[D_8010C77A], D_8010C77A, t, u, w, c);
            break;
        case 33:
            w = read_be16(D_8010C784);
            D_8010C784 += 2;
            D_800F7D28[D_8010C77A].unk74 = w;
            break;
        case 34:
            w = read_be16_signed(D_8010C784);
            D_8010C784 += 2;
            D_800F7D28[D_8010C77A].unk7E = w;
            break;
        case 35:
            D_800F7D28[D_8010C77A].unk4 = D_800F7D28[D_8010C77A].unkA;
            break;
        case 36:
            if (D_800F7852 != 1) {
                scene_camera_follow(0, *D_8010C784++);
            } else {
                D_800FBE4F = *D_8010C784++;
            }
            break;
        case 37:
            if (D_800F7852 != 1) {
                scene_camera_follow(1, *D_8010C784++);
            } else {
                D_800FBE4F = *D_8010C784++;
            }
            break;
        case 38:
            sav = scene_nearest_mate_get(0, *D_8010C784++);
            camera_focus_set(sav);
            break;
        case 39:
            sav = scene_nearest_mate_get(1, *D_8010C784++);
            camera_focus_set(sav);
            break;
        case 40:
            scene_camera_follow(0, 0x16);
            break;
        case 41:
            c2 = *D_8010C784++;
            if (c2 < 0xFF) {
                camera_script_start(c2);
            } else {
                camera_mode_set(6, 1);
            }
            break;
        case 42:
            task_pause(5);
            flag = 1;
            break;
        case 43:
            if (flag == 1) {
                task_resume(5);
            }
            flag = 0;
            break;
        case 48:
            c2 = *D_8010C784++; if (c2 == 0xFF) c2 = sav;
            break;
        case 49:
            c2 = *D_8010C784++;
            if (D_800F7C18 == 0) {
                sfx_play(sav);
            }
            break;
        case 50:
            music_request_play(*D_8010C784++, 1);
            break;
        case 51:
            D_8010C788 = *D_8010C784++;
            if (D_8010C788 == 0) {
                D_8010C789 = 0;
            } else {
                D_8010C789 = 1;
            }
            D_8010C780 = D_8010C784;
            break;
        case 52:
            D_8010C788 -= D_8010C789;
            if (D_8010C788 != 0) {
                D_8010C784 = D_8010C780;
            }
            break;
        case 53:
            D_800F9440 = 0x7FFF000;
            players_reset_for_scene();
            D_800F7852 = 2;
            break;
        case 44:
            fade_in_black(D_8010C778);
            break;
        case 45:
            fade_out_black(D_8010C778);
            break;
        case 46:
            while (fade_running_check() == -1) {
                task_sleep(1);
            }
            break;
        case 47:
            D_8010C778 = *D_8010C784++;
            break;
        case 54:
            x = read_be16(D_8010C784);
            D_8010C784 += 2;
            if (x == 0) {
                for (;;) {
                    task_sleep(0xFF);
                }
            }
            task_sleep(x);
            break;
        case 55:
            return;
        }
    }
}
