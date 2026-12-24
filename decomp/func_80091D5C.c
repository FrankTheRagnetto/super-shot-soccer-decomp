/* match_kits_choose - Decides which kit each team wears (first or second, to avoid a colour clash) and which goalkeeper kit each one uses, from a team-vs-team table. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
extern u8 D_800DBA20[][35];
extern u16 D_800E971C;
extern u16 D_800E971E;
extern u8 D_800F7C5B;
extern u8 D_800F7C5D;
extern u8 D_800F7C54;
extern u8 D_800F7C55;

void match_kits_choose(s32 side)
{
    if (side == 0) {
        D_800F7C5B = 0;
        if (D_800DBA20[D_800E971C][D_800E971E] & 0x80) {
            D_800F7C5D = 0;
        } else {
            D_800F7C5D = 1;
        }
    } else {
        D_800F7C5D = 0;
        if (D_800DBA20[D_800E971E][D_800E971C] & 0x80) {
            D_800F7C5B = 0;
        } else {
            D_800F7C5B = 1;
        }
    }
    D_800F7C54 = D_800DBA20[D_800E971C][D_800E971E] & 0x1F;
    D_800F7C55 = D_800DBA20[D_800E971E][D_800E971C] & 0x1F;
}
