/* match_event_next - Takes the next waiting match event (pass, shot, foul, goal, ball out...) and turns it into the play state the match should go to, for the right team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 a; u8 b; u8 c; } Ent;
extern s8 D_800FB585;
extern u16 D_800F1070;
extern u16 D_800F77A8;
extern Ent D_800F7CB8[];
extern u16 D_800FB586;
extern u16 D_800FB588;
extern u8 D_800F0FA7;
extern u8 D_800F7C70;
extern u8 D_800E9620;
void control_switch_tasks_start();

u8 match_event_next(void) {
    u8 c;
    u8 off;


    if (D_800FB585 == 0) {
        return 0;
    }
    if (D_800F1070 >= D_800F77A8) {
        D_800F77A8 = 0;
        D_800F1070 = 0;
        return 0;
    }
    c = D_800F7CB8[D_800F1070].a;
    D_800FB586 = D_800F7CB8[D_800F1070].b;
    D_800FB588 = D_800F7CB8[D_800F1070].c;
    D_800F1070++;
    off = (D_800FB586 > 10) * 32;
    switch (c) {
    case 1:
        c = off + 5;
        break;
    case 0:
        c = off + 4;
        break;
    case 2:
        c = off + 6;
        break;
    case 4:
        c = off + 8;
        break;
    case 5:
        c = off + 9;
        break;
    case 6:
        c = off + 10;
        break;
    case 7:
        c = off + 11;
        break;
    case 8:
        c = off + 14;
        break;
    case 3:
    case 9:
        c = off + 7;
        break;
    case 10:
        c = off + 12;
        break;
    case 11:
        c = 0xF;
        if (D_800FB586 < 11) {
            c = 0x2F;
        }
        break;
    case 13:
        c = 0x14;
        if (D_800F0FA7 == 0) {
            c = 0x34;
        }
        break;
    case 14:
        c = 0x34;
        if (D_800F0FA7 == 0) {
            c = 0x14;
        }
        break;
    case 15:
        c = 0x11;
        if (D_800F7C70 == 0) {
            c = 0x31;
        }
        break;
    case 16:
        if (D_800F0FA7 == 0) {
            c = 0x13;
            if (D_800F7C70 == 0) {
                c = 0x32;
            }
        } else {
            c = 0x12;
            if (D_800F7C70 == 0) {
                c = 0x33;
            }
        }
        break;
    case 17:
        if (D_800F0FA7 == 0) {
            c = 0x33;
            if (D_800F7C70 == 1) {
                c = 0x12;
            }
        } else {
            c = 0x32;
            if (D_800F7C70 == 1) {
                c = 0x13;
            }
        }
        break;
    case 18:
        D_800E9620 = 2;
        control_switch_tasks_start();
        c = 0;
        break;
    }
    return c;
}
