/* players_ball_distances_update - Each frame works out how far every player is from the ball and in which direction, both now and for where the ball is about to be, so all the players' decisions can use it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 pad2[0x16]; s32 x, y, z; u8 pad24[0xC]; s32 speed; u8 pad34[0xCC]; } Obj;
typedef struct { s32 x, y, z, w; } TrailPoint;
typedef struct { s32 x, y; } V2;
extern Obj D_800F7D28[];
extern TrailPoint D_800F7918[];
extern V2 D_800FC220;
extern u8 D_800F0F42, D_800E974C, D_800E974D;
extern u32 D_800E9780[], D_800F0F48[], D_800F0FB8[];
extern s16 D_800F9560[], D_800E9720[];
extern u16 D_800E9750[];
s32 ratan2_v4(s32, s32);
void obj_predict_position();

void players_ball_distances_update(void)
{
    V2 v;
    s32 bx, by, dx, dy, t;
    u16 i;
    u8 r;

    r = 1;
    if (D_800F0F42 < 0x17) {
        if (D_800E974C == D_800F0F42) {
            if (D_800F7D28[D_800E974C].flags & 0x400) {
                r = 0;
            } else {
                r = 1;
            }
        }
        if (D_800E974D == D_800F0F42) {
            if (D_800F7D28[D_800E974D].flags & 0x400) {
                r = 0;
            }
        }
    }
    if (r == 1) {
        bx = D_800F7D28[23].x;
        by = D_800F7D28[23].y;
        for (i = 0; i < 22; i++) {
            dx = D_800F7D28[i].x - bx;
            dy = D_800F7D28[i].y - by;
            D_800F9560[i] = ratan2_v4(dx, dy);
            dx >>= 12;
            dy >>= 12;
            D_800E9780[i] = dx * dx + dy * dy;
        }
        if (D_800F0F42 == 0x17) {
            t = D_800F7D28[23].speed;
            if (t > 0x5F000) {
                t = 0x5F000;
            }
            t >>= 14;
            bx = D_800F7918[t].x;
            by = D_800F7918[t].y;
        for (i = 0; i < 22; i++) {
            dx = D_800F7D28[i].x - bx;
            dy = D_800F7D28[i].y - by;
            D_800E9720[i] = ratan2_v4(dx, dy);
            dx >>= 12;
            dy >>= 12;
            D_800F0F48[i] = dx * dx + dy * dy;
        }
            bx = D_800FC220.x;
            by = D_800FC220.y;
        for (i = 0; i < 22; i++) {
            dx = D_800F7D28[i].x - bx;
            dy = D_800F7D28[i].y - by;
            D_800E9750[i] = ratan2_v4(dx, dy);
            dx >>= 12;
            dy >>= 12;
            D_800F0FB8[i] = dx * dx + dy * dy;
        }
        } else {
            obj_predict_position(&v, &D_800F7D28[D_800F0F42], 10);
            bx = v.x;
            by = v.y;
        for (i = 0; i < 22; i++) {
            dx = D_800F7D28[i].x - bx;
            dy = D_800F7D28[i].y - by;
            D_800E9720[i] = ratan2_v4(dx, dy);
            dx >>= 12;
            dy >>= 12;
            D_800F0F48[i] = dx * dx + dy * dy;
        }
            obj_predict_position(&v, &D_800F7D28[D_800F0F42], 15);
            bx = v.x;
            by = v.y;
        for (i = 0; i < 22; i++) {
            dx = D_800F7D28[i].x - bx;
            dy = D_800F7D28[i].y - by;
            D_800E9750[i] = ratan2_v4(dx, dy);
            dx >>= 12;
            dy >>= 12;
            D_800F0FB8[i] = dx * dx + dy * dy;
        }
        }
    } else {
        bx = D_800F7D28[23].x;
        by = D_800F7D28[23].y;
        for (i = 0; i < 22; i++) {
            dx = D_800F7D28[i].x - bx;
            dy = D_800F7D28[i].y - by;
            if (D_800F0F42 == i) {
                D_800E9750[i] = D_800E9720[i] = D_800F9560[i] = ratan2_v4(dx, dy);
            }
            dx >>= 12;
            dy >>= 12;
            D_800F0FB8[i] = D_800F0F48[i] = D_800E9780[i] = dx * dx + dy * dy;
        }
    }
}
