/* player_set_run_route - The team-tactics script uses it to give an off-ball player a loop of four points to keep running through (for example a decoy or overlapping run), turned around for the team attacking the other way. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[3]; u8 f3; u8 pad2[0x98 - 4]; s32 f98[4][2]; u8 pad3[0xCA - 0xB8]; u8 fCA; u8 pad4[0x100 - 0xCB]; } P;
extern P D_800F7D28[];

void player_set_run_route(u8 arg0, u8 arg1, s8 arg2, u8 arg3, s32 *arg4, s32 *arg5) {
    u8 s = D_800F7D28[arg3].f3;
    if (s == 0 || s == 2 || s == 3 || s == 16 || s == 17) {
        if (s != 0) {
            D_800F7D28[arg3].f3 = arg0;
        }
        D_800F7D28[arg3].fCA = arg1;
        if (arg2 == 0) {
            D_800F7D28[arg3].f98[0][0] = arg4[0];
            D_800F7D28[arg3].f98[0][1] = arg5[0];
            D_800F7D28[arg3].f98[1][0] = arg4[1];
            D_800F7D28[arg3].f98[1][1] = arg5[1];
            D_800F7D28[arg3].f98[2][0] = arg4[2];
            D_800F7D28[arg3].f98[2][1] = arg5[2];
            D_800F7D28[arg3].f98[3][0] = arg4[3];
            D_800F7D28[arg3].f98[3][1] = arg5[3];
        } else {
            D_800F7D28[arg3].f98[0][0] = -arg4[0];
            D_800F7D28[arg3].f98[0][1] = -arg5[0];
            D_800F7D28[arg3].f98[1][0] = -arg4[1];
            D_800F7D28[arg3].f98[1][1] = -arg5[1];
            D_800F7D28[arg3].f98[2][0] = -arg4[2];
            D_800F7D28[arg3].f98[2][1] = -arg5[2];
            D_800F7D28[arg3].f98[3][0] = -arg4[3];
            D_800F7D28[arg3].f98[3][1] = -arg5[3];
        }
    }
}
