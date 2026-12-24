/* ball_zone_change_react - Reacts to the ball passing from one zone to another: reports it leaving the pitch or crossing the goal line, and bounces it off posts, crossbar and net with sound, or lets it into the net. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x18]; s32 x18; s32 x1C; s32 x20; } Cam;
extern s32 D_80102A5C;
extern Cam D_80102A60;
extern s32 D_80102A78;
void fatal_error();
void match_event_push();
int ball_bounce_sideways(void);
int ball_bounce_lengthways(void);
void ball_bounce_vertical(void);
void ball_slow_down(s32);
void ball_scale_lift(u16);
void ball_enter_net(void);
void sfx_play(s32);

s32 ball_zone_change_react(u16 cmd, s32 a1, s32 a2, s32 a3, s8 a4)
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
            match_event_push(0xF, 0, 0);
        }
        break;
    case 3:
        if (a4 != 0) {
            break;
        }
        if (D_80102A5C != 4) {
            D_80102A5C = 4;
            if (D_80102A78 > 0) {
                match_event_push(0x10, 0, 0);
            } else {
                match_event_push(0x11, 0, 0);
            }
        }
        break;
    case 4:
        match_event_push(0x12, 0, 0);
        if (D_80102A5C == 0) {
            r = ball_bounce_lengthways();
        } else {
            r = ball_bounce_sideways();
        }
        if (r == 0) {
            goto l80;
        }
        goto lA6;
    case 5:
        match_event_push(0x12, 0, 0);
        if (D_80102A5C == 0) {
            r = ball_bounce_lengthways();
        } else {
            r = ball_bounce_sideways();
        }
        if (r == 0) {
        l80:
            ball_slow_down(0x80);
        } else {
        lA6:
            ball_slow_down(0xA6);
        }
        sfx_play(0xD);
        ret = -1;
        break;
    case 6:
        match_event_push(0x12, 0, 0);
        if (D_80102A5C != 0) {
            if ((u32)(a2 + 0x21E098) > 0x43C130) {
                ball_bounce_sideways();
            } else {
                ball_bounce_vertical();
            }
            goto l80;
        }
        if (ball_bounce_lengthways() == 0) {
            ball_slow_down(0x80);
        } else {
            ball_slow_down(0xA6);
        }
        sfx_play(0xD);
    neg:
        ret = -1;
        break;
    case 7:
        if (a4 != 0) {
            break;
        }
        if (D_80102A5C != 2) {
            D_80102A5C = 2;
            match_event_push(0xD, 0, 0);
        }
        break;
    case 8:
        if (a4 != 0) {
            break;
        }
        if (D_80102A5C != 3) {
            D_80102A5C = 3;
            match_event_push(0xE, 0, 0);
        }
        break;
    case 9:
        
        if (D_80102A60.x18 > 0x1CF5C21) {
            ret = -1; ball_enter_net(); break;
        }
        ball_bounce_sideways();
        if (D_80102A60.x20 > 0x12F1A9) {
            ball_bounce_vertical();
        }
        ball_slow_down(0x80);
        goto neg;
    case 10:
        
        if (D_80102A60.x18 < -0x1CF5C21) {
            ball_enter_net(); ret = -1; break;
        }
        ball_bounce_sideways();
        if (D_80102A60.x20 > 0x12F1A9) {
            ball_bounce_vertical();
        }
        ball_slow_down(0x80);
        goto neg;
    case 11:
        if (a3 > 0x12F1A8) goto far;
        r = a1 > 0x1CF5C21;
        goto test;
    case 12:
        if (a3 > 0x12F1A8) {
        far:
            ball_bounce_vertical();
        } else {
            r = a1 < -0x1CF5C21;
        test:
            if (r) {
                ball_bounce_lengthways();
            }
            ball_bounce_sideways();
        }
        ball_scale_lift(0x80);
        ball_slow_down(0x80);
        goto neg;
    case 13:
    case 14:
        break;
    default:
        fatal_error(0x4B, 0x64);
        break;
    }
    return ret;
}
