/* tournament_teams_draw - Draws the teams for a new League or Knockout competition: the player's team plus different random teams, with the player's team put in a random place. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u16 D_800F0E8E;
extern s32 D_8010C558[];
s32 func_80075118(u8);

void func_8008FAC0(s32 arg0)
{
    u8 buf[36];
    s32 i;
    s32 j;
    s32 next;
    u8 k;
    u8 n;

    for (i = 0; i < 0x23; i++) {
        buf[i] = i;
    }
    n = 0x1F;
    i = 1;
    buf[D_800F0E8E] = 0xFF;
    D_8010C558[0] = D_800F0E8E;
    while (i < arg0) {
        k = func_80075118(n) + 1;
        for (j = 0; j < 0x20; j++) {
            if (buf[j] < 0x20) {
                k--;
                if (k == 0) {
                    break;
                }
            }
        }
        next = i + 1;
        D_8010C558[i] = buf[j];
        n--;
        i = next;
        buf[j] = 0xFF;
    }
    i = func_80075118(arg0);
    D_8010C558[0] = D_8010C558[i];
    D_8010C558[i] = D_800F0E8E;
}
