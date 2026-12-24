/* ai_press_ball_carrier - While the other team has the ball in open play, decides how a computer defender goes after it: near the ball he uses one of three pressing styles set by his team's tactic, farther away he runs flat out to where the carrier will be a quarter of a second later. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[0x80];
    u16 x80;
    u8 pad82[0xC9 - 0x82];
    u8 xC9;
} Obj;

typedef struct {
    u8 pad0[0x12];
    u8 x12;
} Obj2;

extern u8 D_800FC377;
extern u8 D_800FC374;
extern u16 D_800FB536;
extern u32 D_800E9780[];
extern u16 D_800E9750[];

int ai_press_style_hold_depth();
int ai_press_style_cover_inside();
int ai_press_style_goal_side();
int stub_return_zero();

void ai_press_ball_carrier(Obj *arg0, u8 arg1, Obj2 *arg2) {
    u8 v;

    if (arg1 < 11) {
        v = D_800FC377;
    } else {
        v = D_800FC374;
    }
    if (D_800FB536 == 9 && v != 0xF) {
        if (D_800E9780[arg1] <= 0x37B950) {
            switch (arg2->x12) {
            case 0:
                ai_press_style_hold_depth(arg0, arg1, arg2);
                break;
            case 1:
                ai_press_style_cover_inside(arg0, arg1, arg2);
                break;
            case 2:
                ai_press_style_goal_side(arg0, arg1, arg2);
                break;
            }
        } else {
            arg0->x80 = D_800E9750[arg1];
            if (stub_return_zero(arg1) == 0) {
                arg0->xC9 = 2;
            } else {
                arg0->xC9 = 1;
            }
        }
    } else {
        arg0->xC9 = 0;
    }
}
