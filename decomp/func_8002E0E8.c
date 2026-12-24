/* obj_predict_position - Works out where a moving player or the ball will be after a number of frames if it keeps its direction and speeds up or slows down as now. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    s32 x;
    s32 y;
} Vec;

typedef struct {
    u8 pad0[4];
    s16 x4;
    u8 pad6[0x18 - 6];
    s32 x18;
    s32 x1C;
    u8 pad20[0x2C - 0x20];
    s32 x2C;
    s32 x30;
    s32 x34;
} Obj;

int rsin();
int rcos_v3();
int func_80075D48();

Vec func_8002E0E8(Obj *arg1, u16 arg2) {
    Vec v;
    s32 h;
    s32 d;
    s32 lim;
    s32 sn;
    s32 cs;
    s32 i;
    s32 next;

    i = 0;
    h = arg1->x30;
    v.x = arg1->x18;
    v.y = arg1->x1C;
    d = arg1->x34;
    lim = arg1->x2C;
    sn = rsin(arg1->x4);
    cs = rcos_v3(arg1->x4);
    for (; next = h + d, i < arg2; i++) {
        if (lim < next) {
            if (d < next - lim) {
                if (d > 0) {
                    next -= d * 2;
                }
            } else {
                next = lim;
            }
        } else if (next < 0) {
            break;
        }
        v.x -= func_80075D48(sn, h);
        v.y -= func_80075D48(cs, h);
        h = next;
    }
    return v;
}
