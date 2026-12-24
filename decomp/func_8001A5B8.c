/* save_data_unpack - Restores game data from a memory-card buffer: either the options, or a cup in progress (team 0's squad, team records, the two teams, round, 16 cup entries). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800E9621;
extern s16 D_800E971C;
extern s16 D_800E971E;
extern u8 D_800F9550;
extern u8 D_800FA288[];
extern u8 D_800FA298[];
extern u8 D_8010C538[];
extern s32 D_8010C558[];
void player_team_set_from_home();

s32 save_data_unpack(u8 *arg0) {
    s32 i;
    s32 ret;
    u8 *dst;

    if (D_800E9621 == 0) {
        dst = D_8010C538;
        for (i = 0; i < 20; i++) {
            dst[i] = *arg0++;
        }
        ret = 0x17;
    } else {
        dst = D_800FA298;
        for (i = 0; i < 160; i++) {
            dst[i] = *arg0++;
        }
        dst = D_800FA288;
        for (i = 0; i < 14; i++) {
            dst[i] = *arg0++;
        }
        D_800E971C = *arg0++;
        ret = 0x11;
        D_800E971E = *arg0++;
        D_800F9550 = *arg0++;
        for (i = 0; i < 16; i++) {
            D_8010C558[i] = *arg0++;
        }
    }
    player_team_set_from_home();
    return ret & 0x14;
}
