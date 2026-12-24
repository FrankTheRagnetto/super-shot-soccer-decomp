/* match_objects_reset - Resets all players and the ball to a standing start, reloads the players' abilities and clears who is marked on the ball. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 f0;
    s8 f2;
    s8 f3;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    u8 pad_E[0x18 - 0xE];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 pad_2C[4];
    s32 f30;
    s32 f34;
    u8 pad_38[0xC3 - 0x38];
    s8 fC3;
    s8 fC4;
    s8 fC5;
    s8 fC6;
    s8 fC7;
    u8 pad_C8;
    s8 fC9;
    u8 pad_CA[0x100 - 0xCA];
} Obj;

extern Obj D_800F7D28[];

void anim_reset(Obj *);
void ball_object_reset(void);
void players_load_abilities(void);
void ball_hand_holder_clear(void);

void match_objects_reset(s8 arg0) {
    Obj *p;
    u8 i;

    p = D_800F7D28;
    for (i = 0; i < 24; i++) {
        p->f28 = 0x2000;
        p->f0 = 0;
        p->f3 = 0;
        p->f2 = 0;
        p->f18 = 0;
        p->f1C = 0;
        p->f20 = 0;
        p->f24 = 0;
        p->f4 = 0;
        p->f6 = 0;
        p->fC = 0;
        p->fA = 0;
        p->f8 = 0;
        p->f30 = 0;
        p->f34 = 0;
        p->fC3 = 8;
        p->fC4 = 8;
        p->fC5 = 0;
        p->fC6 = 8;
        p->fC7 = 8;
        p->fC9 = 0;
        if (arg0 == 1 && i < 23) {
            anim_reset(p);
        }
        p++;
    }
    D_800F7D28[23].f0 = 0x8000;
    ball_object_reset();
    players_load_abilities();
    ball_hand_holder_clear();
}
