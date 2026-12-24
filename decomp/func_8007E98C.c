/* ball_zone_change_react - Reacts to the ball passing from one zone to another: reports it leaving the pitch or crossing the goal line, and bounces it off posts, crossbar and net with sound, or lets it into the net. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x18]; s32 x18; s32 x1C; s32 x20; } Cam;
extern s32 D_80102A5C;
extern Cam D_80102A60;
extern s32 D_80102A78;
void func_800143C0();
void func_8002E9EC();
int func_8007E46C(void);
int func_8007E4CC(void);
void func_8007E50C(void);
void func_8007E540(s32);
void func_8007E578(u16);
void func_8007EFA8(void);
void func_8008DFF0(s32);

s32 func_8007E98C(u16 cmd, s32 a1, s32 a2, s32 a3, s8 a4)
{
    s32 ret;
    s32 r;

    ret = 0;
    switch (cmd) {
    case 0:
        break;
    case 1:
        if (a4 != 0) {
            break;
        }
        if (D_80102A5C != 0) {
            D_80102A5C = 0;
        }
        break;
    case 2:
        if (a4 != 0) {
            break;
        }
        if (D_80102A5C != 1) {
            D_80102A5C = 1;
            func_8002E9EC(0xF, 0, 0);
        }
        break;
    case 3:
        if (a4 != 0) {
            break;
        }
        if (D_80102A5C != 4) {
            D_80102A5C = 4;
            if (D_80102A78 > 0) {
                func_8002E9EC(0x10, 0, 0);
            } else {
                func_8002E9EC(0x11, 0, 0);
            }
        }
        break;
    case 4:
        func_8002E9EC(0x12, 0, 0);
        if (D_80102A5C == 0) {
            r = func_8007E4CC();
        } else {
            r = func_8007E46C();
        }
        if (r == 0) {
            goto l80;
        }
        goto lA6;
    case 5:
        func_8002E9EC(0x12, 0, 0);
        if (D_80102A5C == 0) {
            r = func_8007E4CC();
        } else {
            r = func_8007E46C();
        }
        if (r == 0) {
        l80:
            func_8007E540(0x80);
        } else {
        lA6:
            func_8007E540(0xA6);
        }
        func_8008DFF0(0xD);
        ret = -1;
        break;
    case 6:
        func_8002E9EC(0x12, 0, 0);
        if (D_80102A5C != 0) {
            if ((u32)(a2 + 0x21E098) > 0x43C130) {
                func_8007E46C();
            } else {
                func_8007E50C();
            }
            goto l80;
        }
        if (func_8007E4CC() == 0) {
            func_8007E540(0x80);
        } else {
            func_8007E540(0xA6);
        }
        func_8008DFF0(0xD);
    neg:
        ret = -1;
        break;
    case 7:
        if (a4 != 0) {
            break;
        }
        if (D_80102A5C != 2) {
            D_80102A5C = 2;
            func_8002E9EC(0xD, 0, 0);
        }
        break;
    case 8:
        if (a4 != 0) {
            break;
        }
        if (D_80102A5C != 3) {
            D_80102A5C = 3;
            func_8002E9EC(0xE, 0, 0);
        }
        break;
    case 9:
        
        if (D_80102A60.x18 > 0x1CF5C21) {
            ret = -1; func_8007EFA8(); break;
        }
        func_8007E46C();
        if (D_80102A60.x20 > 0x12F1A9) {
            func_8007E50C();
        }
        func_8007E540(0x80);
        goto neg;
    case 10:
        
        if (D_80102A60.x18 < -0x1CF5C21) {
            func_8007EFA8(); ret = -1; break;
        }
        func_8007E46C();
        if (D_80102A60.x20 > 0x12F1A9) {
            func_8007E50C();
        }
        func_8007E540(0x80);
        goto neg;
    case 11:
        if (a3 > 0x12F1A8) goto far;
        r = a1 > 0x1CF5C21;
        goto test;
    case 12:
        if (a3 > 0x12F1A8) {
        far:
            func_8007E50C();
        } else {
            r = a1 < -0x1CF5C21;
        test:
            if (r) {
                func_8007E4CC();
            }
            func_8007E46C();
        }
        func_8007E578(0x80);
        func_8007E540(0x80);
        goto neg;
    case 13:
    case 14:
        break;
    default:
        func_800143C0(0x4B, 0x64);
        break;
    }
    return ret;
}
