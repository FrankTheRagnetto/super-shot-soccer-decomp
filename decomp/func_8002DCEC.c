/* ball_predict_path - Simulates the ball's next 48 frames to know where it will be and on which frame it first touches the ground. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x100 - 0x38];
} Obj;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s32 x, y, z, w; } TrailPoint;

extern Obj D_800F7D28[24];
extern TrailPoint D_800F7918[48];
extern VECTOR D_800FC220;

int rsin();
int rcos_v3();
int func_80075D48();
void func_8002E070();

u16 func_8002DCEC(void) {
    VECTOR pos;
    s32 vz;
    s32 speed;
    s32 accel;
    s16 angle;
    s32 spin;
    s32 gravity;
    TrailPoint *p;
    s32 i;
    s32 found;
    u16 ret;

    found = 0;
    p = D_800F7918;
    ret = 0x30;
    i = 0;
    angle = D_800F7D28[23].heading;
    spin = D_800F7D28[23].spin;
    gravity = D_800F7D28[23].gravity;
    speed = D_800F7D28[23].speed;
    accel = D_800F7D28[23].accel;
    vz = D_800F7D28[23].vz;
    pos.vx = D_800F7D28[23].x;
    pos.vy = D_800F7D28[23].y;
    pos.vz = D_800F7D28[23].z;
    do {
        angle += spin;
        pos.vx -= func_80075D48(rsin(angle), speed);
        pos.vy -= func_80075D48(rcos_v3(angle), speed);
        pos.vz += vz;
        if (pos.vz > 0) {
            vz -= gravity;
        } else {
            func_8002E070(&vz, &speed, &accel);
            pos.vz = 0;
            if (!found) {
                ret = i;
                found = 1;
                D_800FC220.vz = 0;
                D_800FC220.vx = pos.vx;
                D_800FC220.vy = pos.vy;
            }
            spin = 0;
        }
        speed += accel;
        if (speed < 0) {
            accel = 0;
            speed = 0;
        }
        i++;
        p->x = pos.vx;
        p->y = pos.vy;
        p->z = pos.vz;
        p->w = speed;
        p++;
    } while (i < 0x30);
    return ret;
}
