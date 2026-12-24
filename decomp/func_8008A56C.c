/* team_attitude_update - Chooses how attacking or defensive each computer-controlled team plays, from its club, the period, the time and the score, before each restart of play. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8  D_800F0E96;
extern u16 D_800F0FAE;
extern u8  D_800E9664;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
extern u16 D_800E971C;
extern u16 D_800E971E;
extern u8  D_800DD3D8[][6][5];
extern u8  D_80104770;
extern u8  D_80104771;
extern u8  D_800F7C70;
extern u8  D_800DDAA0[][2];
extern u8  D_800F77B0;
extern u8  D_800F77B1;

void team_attitude_update(void) {
    s32 row;
    s32 d;

    if (D_800F0E96 < 2) {
        row = D_800F0E96 * 2;
        if (D_800F0FAE < 0x2D1E) {
            row++;
        }
    } else {
        row = D_800F0E96 + 2;
    }
    if (D_800E9664 == 0) {
        d = D_800F0E90 - D_800F0E92;
        if (d < -2) d = -2;
        if (d > 2) d = 2;
        d += 2;
        D_80104770 = D_800DD3D8[D_800E971C][row][d];
    }
    if (D_800E9664 != 3) {
        d = D_800F0E92 - D_800F0E90;
        if (d < -2) d = -2;
        if (d > 2) d = 2;
        d += 2;
        D_80104771 = D_800DD3D8[D_800E971E][row][d];
    }
    if (D_800F7C70 == 0) {
        D_800F77B0 = D_800DDAA0[D_80104770][0];
        D_800F77B1 = D_800DDAA0[D_80104771][1];
    } else {
        D_800F77B0 = D_800DDAA0[D_80104770][1];
        D_800F77B1 = D_800DDAA0[D_80104771][0];
    }
}
