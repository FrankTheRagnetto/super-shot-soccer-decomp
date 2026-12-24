/* players_load_abilities - Copies each player's abilities (speed, acceleration, kick power, height...) from his team's data into the player on the pitch; players who are not playing are parked off the pitch. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x, y, z; } Vec3;
typedef struct { s32 a, b; } Vec2;

typedef struct Obj {
    u16 flags;
    u8 pad02[0x18 - 0x02];
    s32 x;      /* 0x18 */
    s32 y;      /* 0x1C */
    u8 pad20[0x2C - 0x20];
    s32 unk2C;  /* 0x2C */
    u8 pad30[0x38 - 0x30];
    Vec3 p38;   /* 0x38 */
    Vec3 p44;   /* 0x44 */
    s32 u50;    /* 0x50 */
    s32 u54;
    s32 u58;
    s32 u5C;
    s32 u60;
    s32 u64;
    u8 b68, b69, b6A, b6B;
    u8 pad6C[0x100 - 0x6C];
} Obj;

extern Obj D_800F7D28[];
extern int player_off_status_get(u8);
extern void player_speed_get_8f7c(Vec3 *, u8);
extern void player_dribble_chase_speed_get(Vec3 *, u8);
extern void player_speed_get(Vec3 *, u8);
extern void player_ball_speed_get(Vec3 *, u8);
extern u8 player_face_get(u8);
extern u8 player_skin_tone_get(u8);
extern u8 player_head_model_get(u8);
extern u8 player_left_footed_get(u8);
extern void player_body_size_get(Vec2 *, u8);
extern void players_body_scale_set(void);
extern void team_powerup_reapply(void);

void players_load_abilities(void)
{
    Vec3 v;
    Vec2 w;
    Obj *o;
    u8 i;

    o = D_800F7D28;
    i = 0;
    do {
        if (player_off_status_get(i) == 0) {
            o->flags |= 0x8000;
            player_speed_get_8f7c(&v, i);
            o->p38.x = v.x;
            o->p38.y = v.y;
            o->p38.z = v.z;
            player_dribble_chase_speed_get(&v, i);
            o->p44.x = v.x;
            o->p44.y = v.y;
            o->p44.z = v.z;
            player_speed_get(&v, i);
            o->u50 = v.y;
            o->u54 = v.z;
            player_ball_speed_get(&v, i);
            o->u58 = v.y;
            o->u5C = v.z;
            o->b69 = player_face_get(i);
            o->b68 = player_skin_tone_get(i);
            o->b6A = player_head_model_get(i);
            o->b6B = player_left_footed_get(i);
            player_body_size_get(&w, i);
            o->u60 = w.a;
            o->u64 = w.b;
            o->unk2C = o->p38.z;
        } else {
            o->flags = 0x6000;
            o->x = 0;
            o->y = 0x32000;
        }
        o++;
    } while (++i < 0x16);
    players_body_scale_set();
    team_powerup_reapply();
}
