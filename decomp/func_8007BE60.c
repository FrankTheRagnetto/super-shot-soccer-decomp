/* ball_shoot_penalty - Takes a penalty kick: aims at the chosen part of the goal with speed and height from the power gauge and the player's shooting power. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef unsigned int u32; typedef int s32;
typedef struct { u8 data[0x100]; } Player;
typedef struct {
    Player players[23];
    u8 pad1700[4];
    s16 unk1704;
    u8 pad1706[0x22];
    int unk1728;
    int pad172C;
    int unk1730;
} Game;
extern Game D_800F7D28;
extern u8 D_800F0E96[];
extern int D_800DC438[];
extern s16 D_800DC4B8[];
extern int D_800DCD50[];
extern int D_80079C8C[];
void func_8008DFF0(int);
void func_800921EC(int, u8);
void func_8007CA80(void);
int func_8007A0D8(Player *, u8);
int func_80087958(u8);
int func_80079160(u8);
void func_8007DFBC(s16);
void func_8002DB80(void);
void func_80014550(void *, int);

void func_8007BE60(u8 arg0) {
    u32 idx;
    s32 k;
    s32 a;
    s16 b;

    func_8008DFF0(0xB);
    if (D_800F0E96[0] < 4) {
        func_800921EC(8, arg0);
    }
    func_8007CA80();
    D_800F7D28.unk1704 = func_8007A0D8(&D_800F7D28.players[arg0], arg0);
    idx = (u16)func_80087958(arg0) * 0x33U >> 7;
    k = func_80079160(arg0);
    a = D_800DC438[idx + 8] * k;
    b = D_800DC4B8[idx + 8] * k;
    a += D_800DC438[idx];
    D_800F7D28.unk1728 = D_800DCD50[0];
    D_800F7D28.unk1730 = a;
    func_8007DFBC(b + D_800DC4B8[idx]);
    func_8002DB80();
    func_80014550(D_80079C8C, 0x27);
}
