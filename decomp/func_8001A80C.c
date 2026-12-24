/* frame_draw_match - Draws one whole frame of the match: camera, pitch and stadium, sky, flags, players, ball, markers, score display and weather, with slightly different steps for live play, pause or replay, and scripted scenes. */
typedef signed char s8;   typedef unsigned char u8;
typedef int s32;          typedef unsigned int u32;
typedef struct { u8 b[0x14]; } GsOT;

extern s32 D_800E9628;
extern s8 D_800F77AA;
extern u8 D_800DB410[];
extern GsOT D_800F78E0[];
extern u8 D_800F7852;
extern u8 D_800F0E96;
extern u8 D_800FBE75;
extern s8 D_800FA488;

void func_80025150();
void func_8001AC88();
void func_8002AA4C();
void func_8002B570();
void func_800AB088();
void func_8001BC40();
void func_8001C8EC();
void func_8001CC6C();
void func_8001ED24();
void func_8001AA68();
void func_8001ADE4();
void func_8002DA30();
void func_80024BDC();
void func_8002BB74();
void func_80086C1C();
void func_8004F808();
void func_8001D2E8();
void func_8002B0E4();
void func_8008DB98();

void func_8001A80C(void) {
    func_80025150();
    func_8001AC88();
    func_8002AA4C(D_800E9628);
    func_8002B570();
    if (D_800F77AA == 1) {
        func_800AB088(D_800DB410, &D_800F78E0[D_800E9628], 1);
    }
    func_8001BC40(D_800E9628);
    switch (D_800F7852) {
    case 0:
        func_8001C8EC();
        func_8001CC6C();
        func_8001ED24(D_800E9628);
        func_8001AA68(D_800E9628);
        func_8001ADE4();
        func_8002DA30();
        func_80024BDC();
        func_8002BB74();
        func_80086C1C();
        if (D_800F0E96 < 4) {
            func_8004F808();
        }
        break;
    case 1:
        func_8001D2E8();
        func_8001ED24(D_800E9628);
        func_8001AA68(D_800E9628);
        if (D_800FBE75 == 0) {
            func_8001ADE4();
        }
        break;
    case 2:
        func_8001C8EC();
        func_8001CC6C();
        func_8001ED24(D_800E9628);
        if (D_800FA488 == 1) {
            func_8001AA68(D_800E9628);
        }
        func_8002DA30();
        break;
    }
    func_8002B0E4();
    func_8008DB98();
}
