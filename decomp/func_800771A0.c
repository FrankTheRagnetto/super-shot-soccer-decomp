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
int func_80078C1C();
int func_80078BE4();
int func_80078C84();
int func_80078CBC();
int func_80078D30();
int func_8004CB38();
int func_8004CB70();
void func_800AC268();
void func_80077BC0();
void func_80015A48();
void func_80015AA4();
void func_80046964();
void func_800469C8();

void func_800771A0(void) {
    s32 run;
    u8 n;
    s16 q;
    s32 i;

    run = 1;
    do {
        switch (*D_801028D4++) {
        case 0:
            D_801028C0 = func_80078C1C();
            break;
        case 1:
            D_801028C4 = func_80078BE4();
            break;
        case 2:
            D_801028C8 = func_80078C1C();
            break;
        case 3:
            D_8010292C = func_80078BE4();
            D_801028E6 = 1;
            break;
        case 4:
            D_801028B0 = func_80078C1C();
            break;
        case 5:
            D_801028B4 = func_80078BE4();
            break;
        case 6:
            D_801028B8 = func_80078C1C();
            break;
        case 7:
            D_801028B0 = D_800FB578 + func_80078C1C();
            break;
        case 8:
            D_801028B4 = D_800FB580 + func_80078BE4();
            break;
        case 9:
            D_801028B8 = D_800FB57C + func_80078C1C();
            break;
        case 10:
            D_801029B8.x = func_80078C84();
            break;
        case 11:
            D_801029B8.y = func_80078CBC();
            break;
        case 12:
            D_801028A8 = func_80078BE4();
            break;
        case 13:
            D_800F0FA8 = func_80078D30();
            func_800AC268(D_800F0FA8);
            break;
        case 14:
            D_801028D8 = func_80078C1C();
            break;
        case 15:
            D_801028DC = func_80078BE4();
            break;
        case 16:
            D_801028E0 = func_80078C1C();
            break;
        case 17:
            D_801028CC.x = func_80078C84();
            break;
        case 18:
            D_801028CC.y = func_80078C84();
            break;
        case 19:
            D_80102934 = func_80078BE4();
            break;
        case 20:
            D_80102930 = func_80078D30();
            break;
        case 21:
            D_801028F0 = func_80078BE4();
            break;
        case 22:
            D_801028F4 = func_80078BE4();
            break;
        case 23:
            D_801028F8 = func_80078BE4();
            break;
        case 24:
            D_801028E8 = func_80078C84();
            break;
        case 25:
            D_801028EA = func_80078C84();
            break;
        case 26:
            D_80102950 = func_80078BE4();
            break;
        case 27:
            D_8010294A = func_80078D30();
            break;
        case 28:
            D_80102920 = func_80078C1C();
            D_801028D3 |= 0x80;
            break;
        case 29:
            D_80102924 = func_80078BE4();
            D_801028D3 |= 0x40;
            break;
        case 30:
            D_80102928 = func_80078C1C();
            D_801028D3 |= 0x20;
            break;
        case 31:
            D_80102900.x = func_80078C84();
            D_801028BC |= 0x80;
            break;
        case 32:
            D_80102900.y = func_80078CBC();
            D_801028BC |= 0x40;
            break;
        case 33:
            D_80102968 = func_80078BE4();
            D_801028D3 |= 0x10;
            break;
        case 34:
            D_80102966 = func_80078D30();
            D_801028D3 |= 8;
            break;
        case 35:
            D_80102994 = func_80078BE4();
            break;
        case 36:
            D_80102998 = func_80078BE4();
            break;
        case 37:
            D_80102988 = func_80078C1C();
            break;
        case 38:
            D_8010298C = func_80078BE4();
            break;
        case 39:
            D_80102990 = func_80078C1C();
            break;
        case 40:
            D_80102908.c = func_80078BE4();
            D_80102908.d = func_80078BE4();
            D_80102908.a = func_80078BE4();
            D_80102908.b = func_80078BE4();
            break;
        case 41:
            D_801028E4 = *D_801028D4++;
            break;
        case 42:
            D_801029B4 = *D_801028D4++;
            break;
        case 43:
            do {
                func_80077BC0();
            } while ((D_801028BC | D_801028D3) != 0);
            break;
        case 44:
            D_801029A0 = func_80078BE4();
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
            D_80102968 = func_80078BE4();
            D_801028D3 |= 0x10;
            n = *D_801028D4++;
            D_80102934 = (D_80102968 - D_801028A8) / n;
            break;
        case 51:
            D_80102966 = func_80078D30();
            D_801028D3 |= 8;
            n = *D_801028D4++;
            D_80102930 = (D_80102966 - D_800F0FA8) / n;
            break;
        case 52:
            D_80102920 = func_80078C1C();
            D_801028D3 |= 0x80;
            n = *D_801028D4++;
            D_801028D8 = (D_80102920 - D_801028B0) / n;
            break;
        case 53:
            D_80102924 = func_80078BE4();
            D_801028D3 |= 0x40;
            n = *D_801028D4++;
            D_801028DC = (D_80102924 - D_801028B4) / n;
            break;
        case 54:
            D_80102928 = func_80078C1C();
            D_801028D3 |= 0x20;
            n = *D_801028D4++;
            D_801028E0 = (D_80102928 - D_801028B8) / n;
            break;
        case 55:
            D_80102900.x = func_80078C84();
            D_801028BC |= 0x80;
            n = *D_801028D4++;
            q = func_8004CB38(D_80102900.x, D_801029B8.x) / n;
            if (func_8004CB70(D_80102900.x, D_801029B8.x) > 0) {
                D_801028CC.x = q;
            } else {
                D_801028CC.x = -q;
            }
            break;
        case 56:
            D_80102900.y = func_80078CBC();
            D_801028BC |= 0x40;
            n = *D_801028D4++;
            q = func_8004CB38(D_80102900.y, D_801029B8.y) / n;
            if (func_8004CB70(D_80102900.y, D_801029B8.y) > 0) {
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
                    func_80077BC0();
                }
            }
            for (i = 0; i < n; i++) {
                func_80077BC0();
            }
            break;
        case 61:
            run = 0;
            break;
        case 62:
            func_80015A48();
            D_8010296D = 0;
            D_8010296C = 0;
            if (D_80102940 < 11) {
                D_8010296C = 1;
            } else {
                D_8010296D = 1;
            }
            break;
        case 63:
            func_80015AA4();
            D_8010296D = 0;
            D_8010296C = 0;
            break;
        case 64:
            func_80046964();
            break;
        case 65:
            func_800469C8();
            break;
        }
    } while (run == 1);
}
