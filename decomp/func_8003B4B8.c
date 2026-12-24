/* special_freekick_run_up_and_shoot - Carries out the special free kick: the player runs up while the crowd goes quiet, plays an extra animation before the strike, then fires the very fast flat special shot at the goal. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct {
    u8 pad00[4];
    s16 f4;
    s16 f6;
    u8 pad08[2];
    s16 fA;
    u8 pad0C[0x18 - 0xC];
    s32 x;
    s32 y;
    u8 pad20[0x2C - 0x20];
    s32 f2C;
    s32 f30;
    s32 f34;
    u8 pad38[0x6B - 0x38];
    u8 f6B;
    u8 pad6C[0x100 - 0x6C];
} Obj;

typedef struct { s32 r; s16 ang; u8 div; u8 pad7; u16 w; } Cfg;

extern Obj D_800F7D28[];
extern u32 D_800E9780[];
extern s16 D_800F9560[];
extern Cfg D_800D2AAC;
extern u8 D_800F0F42;

void player_anim_start();
int task_sleep();
int angle_diff();
int angle_midpoint();
void crowd_react_hush();
int dist2_to_attacked_goal();
void player_anim_start_turned();
void anim_wait_end();
int fixed_mul();
int rsin();
int rcos_v3();
void move_to_point_in_frames();
int anim_length();
void player_shoot();
void player_anim_start_add_turn();

void special_freekick_run_up_and_shoot(Obj *arg0, u8 arg1, s16 arg2) {
    VECTOR pos;
    u16 w;
    u8 flip;
    s16 a;
    s16 d;
    s32 ang;
    s32 t;
    u8 dv;
    s32 r;
    s16 b;
    u16 c;
    u8 n;

    flip = arg0->f6B;
    if (flip == 0) {
        a = D_800F9560[arg1];
    } else {
        a = -D_800F9560[arg1];
    }
    arg0->f6 = arg2;
    arg0->f4 = arg2;
    player_anim_start(arg0, arg1, 0x128, 0x100, 0x22, flip);
    arg0->f30 = 0;
    arg0->f2C = 0x14000;
    arg0->f34 = 0x400;
    task_sleep(1);
    while (D_800E9780[arg1] >= 0x67CA) {
        a = D_800F9560[arg1];
        if (D_800E9780[arg1] > 0x18124) {
            d = angle_diff(arg2, a) >> 1;
            if (!flip) {
                a = a + d;
            } else {
                a = a - d;
            }
        }
        arg0->f6 = a;
        arg0->f4 = a;
        task_sleep(1);
    }
    crowd_react_hush();
    dist2_to_attacked_goal(arg0, arg1);
    arg0->f34 = -(arg0->f30 / 15);
    player_anim_start_turned(arg0, arg1, 0x20, 0x100, 0xE3, 0);
    anim_wait_end(arg0);
    ang = D_800D2AAC.ang;
    dv = D_800D2AAC.div;
    w = D_800D2AAC.w;
    r = D_800D2AAC.r;
    if (flip) {
        ang = (s16)-ang;
    }
    t = (s16)angle_midpoint(arg2, arg0->fA);
    b = (s16)angle_diff(t, arg0->fA) / dv;
    t += ang;
    pos.vx = D_800F7D28[23].x + fixed_mul(rsin(t), r);
    pos.vy = D_800F7D28[23].y + fixed_mul(rcos_v3(t), r);
    c = ((D_800D2AAC.div << 8) + 0x80) / dv;
    arg0->f34 = -(arg0->f30 / 4);
    arg0->f6 = arg2;
    player_anim_start_turned(arg0, arg1, w, c, b, 0x10);
    move_to_point_in_frames(arg0, &pos, dv);
    task_sleep(4);
    n = ((anim_length(w) - dv) >> 1) + 1;
    arg0->f34 = -arg0->f30 / n;
    D_800F0F42 = arg1;
    player_shoot(arg0, arg1, arg2, 7);
    anim_wait_end(arg0);
    arg0->f6 = D_800F9560[arg1];
    player_anim_start_add_turn(arg0, arg1, 0, 0x100, 0xE3, 0);
    task_sleep(4);
}
