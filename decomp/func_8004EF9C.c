/* ball_touch_record - Remembers who touched the ball last, where, with which foot or head, and his team's active special shot (keeping the touch before), which later gives the goal caption its scorer, assist, shot distance and special-shot name. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u8 pad0[0x18];
    s32 x;
    s32 y;
    u8 pad20[0x6E - 0x20];
    u16 unk6E;
} Obj;
typedef struct Hit {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s32 x;
    s32 y;
} Hit;
extern Hit D_800E9638[2];
extern u8 D_800FC376;
extern u8 D_800FC379;

void ball_touch_record(Obj *arg0, u8 arg1, u8 arg2, u8 arg3) {
    D_800E9638[1].a = D_800E9638[0].a;
    D_800E9638[1].b = D_800E9638[0].b;
    D_800E9638[1].c = D_800E9638[0].c;
    D_800E9638[1].x = D_800E9638[0].x;
    D_800E9638[1].y = D_800E9638[0].y;
    D_800E9638[1].d = D_800E9638[0].d;
    D_800E9638[0].a = arg1;
    D_800E9638[0].b = arg2;
    D_800E9638[0].x = arg0->x;
    D_800E9638[0].y = arg0->y;
    if (arg1 < 0xB) {
        D_800E9638[0].d = D_800FC376;
    } else {
        D_800E9638[0].d = D_800FC379;
    }
    if (arg3 == 0) {
        switch (arg0->unk6E & 0xFFFE) {
        case 0xF2:
        case 0x134:
            arg3 = (arg0->unk6E + 1) & 1;
            break;
        case 0x98:
        case 0xA2:
        case 0x1E2:
        case 0x1E8:
            arg3 = 2;
            break;
        case 0x96:
        case 0x9A:
        case 0x9C:
        case 0x1E4:
        case 0x1E6:
            arg3 = 2;
            break;
        default:
            arg3 = arg0->unk6E & 1;
            break;
        }
    }
    D_800E9638[0].c = arg3;
}
