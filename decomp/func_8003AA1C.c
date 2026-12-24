/* penalty_take - Behaviour 11: the player taking a penalty, in the match or in the shoot-out, waits for the shoot button (or about 300 frames), aims with the direction held on the pad, then runs up and shoots; the computer picks one of three directions at random. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags;      /* 0x00 */
    u16 pad02;
    u16 u4;         /* 0x04 */
    u16 u6;         /* 0x06 */
    u16 pad08;
    u16 uA;         /* 0x0A */
    u8 pad0C[0x5F];
    u8 side;        /* 0x6B */
    u8 pad6C[0x14];
    s16 u80;        /* 0x80 */
    s16 u82;        /* 0x82 */
    u8 pad84[0x3C];
    u8 uC0;         /* 0xC0 */
    u8 padC1;
    u8 uC2;         /* 0xC2 */
} Obj;

extern s8 D_800ECDC8[];
extern u8 D_800F0E96[];
extern u8 D_800F0EE5[];
extern u8 D_800F0F42[];
extern u16 D_800FB536[];
extern u16 D_800F0FB0[];
extern u16 D_800F7D0C[];
extern u16 D_800F77BC[];
extern u8 D_800FBE5C[];
extern u16 D_800F9560[];
s32 player_action_changed(Obj *);
void player_place_around_ball(Obj *, u8, s16, s32);
s16 pad_direction_world(s32);
int attack_heading(u8);
void player_stop_stand(Obj *, u8);
s32 players_settled_check(Obj *, u8, u16 *);
u8 rand_byte(void);
u8 rand_below(u8);
void controls_turn_set();
void kick_charge_start(u8);
s32 shot_power_charge_78f0(u8);
void task_sleep();
int penalty_aim_get();
void set_piece_run_up_and_kick();

void penalty_take(Obj *o, u8 id) {
    s32 ang;
    s32 off;
    s32 pad;
    u16 i;
    u16 flags;
    u16 sp18;
    u8 r;
    u8 k;

    D_800F0EE5[0] = id;
    D_800F0F42[0] = id;
    if (D_800FB536[0] == 8) {
        ang = -0x400;
    } else {
        ang = attack_heading(id);
    }
    o->u6 = o->uA = ang;
    o->u80 = -0x400;
    o->u82 = -0x400;
    task_sleep(2);
    controls_turn_set(ang);
    off = -0x155;
    if (o->side == 0) {
        off = 0x155;
    }
    player_place_around_ball(o, id, ang + off, 0x204188);
    player_stop_stand(o, id);
    o->uC2 = 0;
    while (D_800ECDC8[0] != 1) {
        task_sleep(1);
    }
    flags = o->flags;
    if (flags & 4) {
        pad = flags & 3;
        i = 0;
        while (i < 300 && !(D_800F0FB0[pad] & D_800F7D0C[pad])) {
            task_sleep(1);
            i++;
        }
        if (D_800F77BC[(u8)pad] & 0xF000) {
            o->u80 = pad_direction_world(pad);
        } else {
            o->u80 = -0x400;
        }
    } else {
        sp18 = rand_below(0xC) + 0x18;
        while (players_settled_check(o, id, &sp18) != 0) {
            task_sleep(1);
        }
        o->u6 = o->u4;
        r = rand_byte();
        k = r >= 0x55;
        if (r >= 0xA9) {
            k++;
        }
        switch (k) {
        case 0:
            o->u80 = 0x200;
            break;
        case 1:
            o->u80 = 0x400;
            break;
        case 2:
            o->u80 = 0x600;
            break;
        }
        o->uC0 = rand_below(0xA) + 2;
    }
    kick_charge_start(id);
    shot_power_charge_78f0(id);
    o->uC2 = 1;
    if (D_800F0E96[0] < 4) {
        D_800FBE5C[0] = 0xA;
    }
    o->u82 = penalty_aim_get(o, id);
    set_piece_run_up_and_kick(o, id, ang, 0x50, 0x1F);
    o->u4 = o->u6 = D_800F9560[id];
    while (player_action_changed(o) != 1) {
        task_sleep(3);
    }
}
