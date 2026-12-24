/* player_pass_if_owner - If the player still has the ball he passes it to the chosen team-mate, aiming further ahead of him when it is a through pass, and the ball becomes free; the pass-chain special uses its own version of the kick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s8 a; s8 pad1[3]; s8 b; s8 pad5; } TeamCfg;
typedef struct Obj {
    u8 pad00[0x30];
    s32 speed;
    u8 pad34[0x100 - 0x34];
} Obj;

extern u8 D_800F0F42;
extern u8 D_800F7C71;
extern u8 D_800F0EE5;
extern u8 D_800E9624;
extern u8 D_800FC1E0;
extern TeamCfg D_80102850[];
extern Obj D_800F7D28[];
extern void ball_touch_record(s32, s32, s32, s32);
extern void match_event_push(s32, s32, s32);
extern int special_shot_family_get(s32);
extern void special19_pass_to_player(s32, s32);
extern void ball_pass_to_player(s32, s32);

void player_pass_if_owner(s32 arg0, u8 who, u16 kind, u8 obj)
{
    s32 t;
    s32 speed;

    if (D_800F0F42 == who) {
        D_800F7C71 = who;
        ball_touch_record(arg0, who, 0, 0);
        D_800F0EE5 = D_800F0F42 = 0x17;
        D_800E9624 = 4;
        match_event_push((u8)kind, who, obj);
        if (kind == 2) {
            D_800FC1E0 = who;
        }
        t = (who < 11) ^ 1;
        if (D_80102850[t].a == 1) {
            if (D_80102850[t].b == 1) {
                speed = D_800F7D28[obj].speed;
            } else {
                speed = D_800F7D28[obj].speed / 10;
            }
        } else {
            speed = D_800F7D28[obj].speed / 10;
        }
        if (special_shot_family_get(who) == 0x13) {
            special19_pass_to_player(who, obj);
        } else {
            ball_pass_to_player(obj, speed);
        }
    }
}
