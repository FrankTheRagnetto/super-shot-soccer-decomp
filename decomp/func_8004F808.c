/* ball_auto_trap_chooser - Each frame while the ball is loose, picks for each team the one player who should go and trap it (the last toucher, the team's chosen receiver, or the first outfield player able to reach it) and sends him. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;       /* 0x00 proven: func_800213DC.c (+63).  meaning: names.tsv -- 0x8000 task alive
                        (match_resume_object_tasks), 0x2000 not selectable (player_nearest_ball_selectable),
                        low bits = pad|4 when a human drives him (controlled_set_team0) */
    u8  unk02;       /* 0x02 proven: func_8002E6C8.c (+12); func_8003F88C.c sets 0x16 when charging a shot */
    u8  action;      /* 0x03 proven: func_800213DC.c (+13).  meaning: names.tsv player_set_formation_target */
    s16 heading;     /* 0x04 proven: func_8002DBE4.c (+30).  meaning: names.tsv ball_bounce_sideways (0..0xFFF) */
    s16 spin;        /* 0x06 proven: func_8002DBE4.c (+8).   meaning: names.tsv object_flight_step "angle+=spin" */
    s16 unk08;       /* 0x08 proven: func_8002E6C8.c */
    s16 unk0A;       /* 0x0A proven: func_8002E6C8.c (+3) */
    s16 unk0C;       /* 0x0C proven: func_8002E6C8.c */
    u8  pad0E[0x18 - 0x0E];
    s32 x;           /* 0x18 proven: func_800259EC.c (+45).  pitch length, goals at x = +-0x1C00000 (names.tsv
                        dist2_to_attacked_goal).  20.12 fixed point */
    s32 y;           /* 0x1C proven: func_800259EC.c (+34).  pitch width (names.tsv and many pieces call it "z") */
    s32 z;           /* 0x20 proven: func_800259EC.c (+18).  guess: height (vz/gravity below act on it) */
    s32 vz;          /* 0x24 proven: func_80025A88.c (+17).  meaning: names.tsv ball_bounce_vertical */
    s32 gravity;     /* 0x28 proven: func_800259EC.c (+28).  meaning: names.tsv ball_drop_reset (0x666) */
    s32 unk2C;       /* 0x2C proven: func_800259EC.c (+7); guess: m2c func_800308F8 copies +0x4C here */
    s32 speed;       /* 0x30 proven: func_800259EC.c (+38).  meaning: names.tsv ball_slow_down */
    s32 accel;       /* 0x34 proven: func_800259EC.c (+14).  meaning: names.tsv ball_launch; guess: m2c copies +0x48 */
    u8  pad38[0x40 - 0x38];
    s32 unk40[8];    /* 0x40..0x5C proven: func_8004B278.c (+1) */
    s16 unk60;       /* 0x60 proven: func_800208CC.c */
    s16 pad62;
    s16 unk64;       /* 0x64 proven: func_800208CC.c */
    u8  pad66[0x6C - 0x66];
    u16 unk6C;       /* 0x6C proven: func_8002DBE4.c (+11); u16 in 7 pieces, s16 in 4 */
    u16 unk6E;       /* 0x6E guess: m2c func_800308F8 (compared &0xFFFE) */
    u8  pad70[0x73 - 0x70];
    u8  unk73;       /* 0x73 guess: m2c func_800308F8 (index into D_800D15B4) */
    u16 unk74;       /* 0x74 guess: m2c func_800308F8 */
    u8  pad76[0x80 - 0x76];
    s16 unk80;       /* 0x80 proven: func_8003F954.c (+1); guess: m2c open pieces store a heading here */
    s16 unk82;       /* 0x82 proven: func_8004F69C.c */
    s32 unk84;       /* 0x84 proven: func_800200FC.c */
    u8  pad88[0x8C - 0x88];
    s32 unk8C;       /* 0x8C proven: func_8003C7BC.c (+5) (x/y pair with 0x90) */
    s32 unk90;       /* 0x90 proven: func_8003C7BC.c (+3) */
    s32 unk94;       /* 0x94 proven: func_8007AA78.c (+4) */
    s32 target_x;    /* 0x98 proven: func_80028ECC.c (+2).  meaning: names.tsv player_set_formation_target;
                        ball: kick origin (names.tsv ball_kick_reset) */
    s32 target_y;    /* 0x9C proven: func_80028ECC.c (+1) */
    u8  padA0[0xB8 - 0xA0];
    s32 unkB8;       /* 0xB8 proven: func_8007DE50.c */
    u8  padBC;
    u8  unkBD;       /* 0xBD proven: func_8004F69C.c */
    u8  padBE;
    u8  unkBF;       /* 0xBF proven: func_8003F88C.c (via Obj* arg), zeroed with shot_power */
    u8  shot_power;  /* 0xC0 proven: func_8003F88C.c (via Obj* arg).  meaning: names.tsv shot_power_charge (+=3) */
    u8  padC1;
    u8  unkC2;       /* 0xC2 proven: func_8004F69C.c */
    u8  unkC3[5];    /* 0xC3..0xC7 proven: func_8002E6C8.c, func_80073D54.c (s8 in one, u8 in other) */
    u8  padC8;
    u8  unkC9;       /* 0xC9 proven: func_8002E6C8.c */
    u8  formation;   /* 0xCA proven: func_80028ECC.c.  guess (names.tsv): formation slot set with target_x/y */
    u8  padCB;
    u16 unkCC; u16 unkCE; /* 0xCC proven: func_80079E00.c, func_8007CA80.c */
    u8  unkD0;       /* 0xD0 proven: func_8007CA80.c (+1).  meaning (ball): names.tsv ball_kick_reset sets 0x1F */
    u8  kick;        /* 0xD1 proven: func_8007CA80.c (+2).  meaning (ball): names.tsv ball_kick_reset, 0x6A = none */
    u8  unkD2;       /* 0xD2 proven: func_80045F4C.c (+2) */
    u8  padD3[0xD8 - 0xD3];
    s32 prev_x;      /* 0xD8 proven: func_8002DBE4.c (+1).  guess: previous position (px/py/pz in that piece) */
    s32 prev_y;      /* 0xDC proven: func_8002DBE4.c */
    s32 prev_z;      /* 0xE0 proven: func_8002DBE4.c */
    u8  padE4[0x100 - 0xE4];
} Obj;
typedef char sss_check_Obj[(sizeof(Obj) == 0x100) ? 1 : -1];
extern Obj D_800F7D28[];
extern s32 D_800FC3E0;
extern s8 D_800F7CD6;
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800F7C5A;
extern u8 D_800F7C5C;
int func_8004FA94();
int func_8004F7B4();
int func_8004F594();

void func_8004F808(void) {
    u16 n;
    s32 i;
    Obj *p;

    if (D_800FC3E0 > 0) {
        D_800FC3E0--;
    }
    if (D_800F7CD6 == 0) {
        return;
    }
    if (D_800F0F42 != 0x17) {
        return;
    }
    if (D_800FC3E0 > 0) {
        return;
    }
    n = D_800F7D28[23].unkCC;
    if (n == 0) {
        return;
    }
    if (D_800F7D28[23].speed < 0xA000) {
        n = 99;
    }
    if (D_800F0EE5 < 11) {
        p = &D_800F7D28[D_800F0EE5];
        if (func_8004FA94(p, D_800F0EE5, 0) == 0) {
            func_8004F7B4(p, D_800F0EE5);
        }
    } else if (D_800F7C5A < 11) {
        p = &D_800F7D28[D_800F7C5A];
        if (func_8004FA94(p, D_800F7C5A, 0) == 0) {
            func_8004F7B4(p, D_800F7C5A);
        }
    } else {
        p = &D_800F7D28[1];
        if (n >= 7 && func_8004F594(0) == 0) {
            for (i = 1; i < 11; i++) {
                if (func_8004FA94(p, (u8)i, 1) == 0) {
                    func_8004F7B4(p, (u8)i);
                    break;
                }
                p++;
            }
        }
    }
    if (D_800F0EE5 >= 11 && D_800F0EE5 < 23) {
        p = &D_800F7D28[D_800F0EE5];
        if (func_8004FA94(p, D_800F0EE5, 0) == 0) {
            func_8004F7B4(p, D_800F0EE5);
        }
    } else if (D_800F7C5C >= 11 && D_800F7C5C < 23) {
        p = &D_800F7D28[D_800F7C5C];
        if (func_8004FA94(p, D_800F7C5C, 0) == 0) {
            func_8004F7B4(p, D_800F7C5C);
        }
    } else if (n >= 7) {
        p = &D_800F7D28[12];
        if (func_8004F594(11) == 0) {
            for (i = 12; i < 22; i++) {
                if (func_8004FA94(p, (u8)i, 1) == 0) {
                    func_8004F7B4(p, (u8)i);
                    break;
                }
                p++;
            }
        }
    }
}
