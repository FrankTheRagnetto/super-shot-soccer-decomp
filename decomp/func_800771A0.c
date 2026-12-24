/* camera_script_run - Plays a camera script: reads its commands one by one (place, turn, zoom, move or follow someone, wait, freeze the match, change colours) and carries them out until the end command. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s16 x, y; } Rot;
typedef struct { s32 a, b, c, d; } Vec4;

extern s32 D_800F0FA8;
extern u8 D_800F7C70;
extern u8 D_800FA4A8[];
extern s32 D_800FB578;
extern s32 D_800FB57C;
extern s32 D_800FB580;
extern u16 D_800FB588;
extern u16 D_800FC360;
extern s32 D_801028A8;
extern s32 D_801028B0;
extern s32 D_801028B4;
extern s32 D_801028B8;
extern u8 D_801028BC;
extern s32 D_801028C0;
extern s32 D_801028C4;
extern s32 D_801028C8;
extern Rot D_801028CC;
extern u8 D_801028D3;
extern u8 *D_801028D4;
extern s32 D_801028D8;
extern s32 D_801028DC;
extern s32 D_801028E0;
extern u8 D_801028E4;
extern u8 D_801028E5;
extern u8 D_801028E6;
extern s16 D_801028E8;
extern s16 D_801028EA;
extern u8 D_801028EE;
extern s32 D_801028F0;
extern s32 D_801028F4;
extern s32 D_801028F8;
extern Rot D_80102900;
extern u8 D_80102906;
extern Vec4 D_80102908;
extern s32 D_80102920;
extern s32 D_80102924;
extern s32 D_80102928;
extern s32 D_8010292C;
extern s16 D_80102930;
extern s32 D_80102934;
extern u8 D_80102938;
extern u8 D_80102940;
extern u16 D_8010294A;
extern s32 D_80102950;
extern s16 D_80102966;
extern s32 D_80102968;
extern u8 D_8010296C;
extern u8 D_8010296D;
extern u8 D_8010297E;
extern s32 D_80102988;
extern s32 D_8010298C;
extern s32 D_80102990;
extern s32 D_80102994;
extern s32 D_80102998;
extern s32 D_801029A0;
extern u8 D_801029B4;
extern Rot D_801029B8;
int cam_script_read_word_mirrored();
int cam_script_read_word();
int cam_script_read_angle();
int cam_script_read_angle_mirrored();
int cam_script_read_short();
int angle_diff();
int angle_sub_signed();
void GsSetProjection();
void camera_update_frame();
void match_pause_tasks();
void match_resume_tasks();
void special_palette_swap_on();
void special_palette_restore();

void camera_script_run(void) {
    s32 run;
    u8 n;
    s16 q;
    s32 i;

    run = 1;
    do {
        switch (*D_801028D4++) {
        case 0:
            D_801028C0 = cam_script_read_word_mirrored();
            break;
        case 1:
            D_801028C4 = cam_script_read_word();
            break;
        case 2:
            D_801028C8 = cam_script_read_word_mirrored();
            break;
        case 3:
            D_8010292C = cam_script_read_word();
            D_801028E6 = 1;
            break;
        case 4:
            D_801028B0 = cam_script_read_word_mirrored();
            break;
        case 5:
            D_801028B4 = cam_script_read_word();
            break;
        case 6:
            D_801028B8 = cam_script_read_word_mirrored();
            break;
        case 7:
            D_801028B0 = D_800FB578 + cam_script_read_word_mirrored();
            break;
        case 8:
            D_801028B4 = D_800FB580 + cam_script_read_word();
            break;
        case 9:
            D_801028B8 = D_800FB57C + cam_script_read_word_mirrored();
            break;
        case 10:
            D_801029B8.x = cam_script_read_angle();
            break;
        case 11:
            D_801029B8.y = cam_script_read_angle_mirrored();
            break;
        case 12:
            D_801028A8 = cam_script_read_word();
            break;
        case 13:
            D_800F0FA8 = cam_script_read_short();
            GsSetProjection(D_800F0FA8);
            break;
        case 14:
            D_801028D8 = cam_script_read_word_mirrored();
            break;
        case 15:
            D_801028DC = cam_script_read_word();
            break;
        case 16:
            D_801028E0 = cam_script_read_word_mirrored();
            break;
        case 17:
            D_801028CC.x = cam_script_read_angle();
            break;
        case 18:
            D_801028CC.y = cam_script_read_angle();
            break;
        case 19:
            D_80102934 = cam_script_read_word();
            break;
        case 20:
            D_80102930 = cam_script_read_short();
            break;
        case 21:
            D_801028F0 = cam_script_read_word();
            break;
        case 22:
            D_801028F4 = cam_script_read_word();
            break;
        case 23:
            D_801028F8 = cam_script_read_word();
            break;
        case 24:
            D_801028E8 = cam_script_read_angle();
            break;
        case 25:
            D_801028EA = cam_script_read_angle();
            break;
        case 26:
            D_80102950 = cam_script_read_word();
            break;
        case 27:
            D_8010294A = cam_script_read_short();
            break;
        case 28:
            D_80102920 = cam_script_read_word_mirrored();
            D_801028D3 |= 0x80;
            break;
        case 29:
            D_80102924 = cam_script_read_word();
            D_801028D3 |= 0x40;
            break;
        case 30:
            D_80102928 = cam_script_read_word_mirrored();
            D_801028D3 |= 0x20;
            break;
        case 31:
            D_80102900.x = cam_script_read_angle();
            D_801028BC |= 0x80;
            break;
        case 32:
            D_80102900.y = cam_script_read_angle_mirrored();
            D_801028BC |= 0x40;
            break;
        case 33:
            D_80102968 = cam_script_read_word();
            D_801028D3 |= 0x10;
            break;
        case 34:
            D_80102966 = cam_script_read_short();
            D_801028D3 |= 8;
            break;
        case 35:
            D_80102994 = cam_script_read_word();
            break;
        case 36:
            D_80102998 = cam_script_read_word();
            break;
        case 37:
            D_80102988 = cam_script_read_word_mirrored();
            break;
        case 38:
            D_8010298C = cam_script_read_word();
            break;
        case 39:
            D_80102990 = cam_script_read_word_mirrored();
            break;
        case 40:
            D_80102908.c = cam_script_read_word();
            D_80102908.d = cam_script_read_word();
            D_80102908.a = cam_script_read_word();
            D_80102908.b = cam_script_read_word();
            break;
        case 41:
            D_801028E4 = *D_801028D4++;
            break;
        case 42:
            D_801029B4 = *D_801028D4++;
            break;
        case 43:
            do {
                camera_update_frame();
            } while ((D_801028BC | D_801028D3) != 0);
            break;
        case 44:
            D_801029A0 = cam_script_read_word();
            break;
        case 45:
            D_801028E6 = *D_801028D4++;
            break;
        case 46:
            D_80102938 = *D_801028D4++;
            break;
        case 47: {
            u8 k = *D_801028D4++;
            D_800FA4A8[k] = *D_801028D4++;
            break;
        }
        case 48:
            D_80102906 = *D_801028D4++;
            break;
        case 49:
            D_801028EE = *D_801028D4++;
            break;
        case 57:
            D_8010297E = *D_801028D4++;
            break;
        case 58:
            D_801028E5 = *D_801028D4++;
            switch (D_801028E5) {
            case 29:
                if (D_800F7C70 == 0) {
                    D_801028E5 = 11;
                } else {
                    D_801028E5 = 0;
                }
                break;
            case 30:
                D_801028E5 = D_800FB588;
                break;
            case 31:
                D_801028E5 = D_800FB588;
                break;
            case 28:
                D_801028E5 = D_800FC360;
                break;
            }
            break;
        case 50:
            D_80102968 = cam_script_read_word();
            D_801028D3 |= 0x10;
            n = *D_801028D4++;
            D_80102934 = (D_80102968 - D_801028A8) / n;
            break;
        case 51:
            D_80102966 = cam_script_read_short();
            D_801028D3 |= 8;
            n = *D_801028D4++;
            D_80102930 = (D_80102966 - D_800F0FA8) / n;
            break;
        case 52:
            D_80102920 = cam_script_read_word_mirrored();
            D_801028D3 |= 0x80;
            n = *D_801028D4++;
            D_801028D8 = (D_80102920 - D_801028B0) / n;
            break;
        case 53:
            D_80102924 = cam_script_read_word();
            D_801028D3 |= 0x40;
            n = *D_801028D4++;
            D_801028DC = (D_80102924 - D_801028B4) / n;
            break;
        case 54:
            D_80102928 = cam_script_read_word_mirrored();
            D_801028D3 |= 0x20;
            n = *D_801028D4++;
            D_801028E0 = (D_80102928 - D_801028B8) / n;
            break;
        case 55:
            D_80102900.x = cam_script_read_angle();
            D_801028BC |= 0x80;
            n = *D_801028D4++;
            q = angle_diff(D_80102900.x, D_801029B8.x) / n;
            if (angle_sub_signed(D_80102900.x, D_801029B8.x) > 0) {
                D_801028CC.x = q;
            } else {
                D_801028CC.x = -q;
            }
            break;
        case 56:
            D_80102900.y = cam_script_read_angle_mirrored();
            D_801028BC |= 0x40;
            n = *D_801028D4++;
            q = angle_diff(D_80102900.y, D_801029B8.y) / n;
            if (angle_sub_signed(D_80102900.y, D_801029B8.y) > 0) {
                D_801028CC.y = q;
            } else {
                D_801028CC.y = -q;
            }
            break;
        case 59:
            D_801028D3 = 0;
            D_801028BC = 0;
            break;
        case 60:
            n = *D_801028D4++;
            if (n == 0) {
                while (1) {
                    camera_update_frame();
                }
            }
            for (i = 0; i < n; i++) {
                camera_update_frame();
            }
            break;
        case 61:
            run = 0;
            break;
        case 62:
            match_pause_tasks();
            D_8010296D = 0;
            D_8010296C = 0;
            if (D_80102940 < 11) {
                D_8010296C = 1;
            } else {
                D_8010296D = 1;
            }
            break;
        case 63:
            match_resume_tasks();
            D_8010296D = 0;
            D_8010296C = 0;
            break;
        case 64:
            special_palette_swap_on();
            break;
        case 65:
            special_palette_restore();
            break;
        }
    } while (run == 1);
}
