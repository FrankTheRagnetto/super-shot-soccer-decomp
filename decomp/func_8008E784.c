/* team_sfx_stop - Stops one of the 12 team-specific sounds (from the team's own sound bank, used by special shots) for the home or away team. */
typedef unsigned char u8; typedef short s16; typedef unsigned int u32;
typedef struct { s16 note; s16 unk2; int unk4; int unk8; } Voice;
extern Voice D_8010C300[12]; extern Voice D_8010C390[12];
extern u8 D_800DDBEB[];
void func_800C5B80(s16);

void func_8008E784(u32 arg0, int arg1) {
    int i;
    if (arg0 < 12) {
        if (arg1 == 0) {
            for (i = 0; i < 12; i++) {
                int key = D_800DDBEB[arg0 * 4];
                if (key == D_8010C300[i].note && key < 0x18) {
                    func_800C5B80(key);
                    D_8010C300[i].note = 0xFF;
                    D_8010C300[i].unk2 = 0;
                    D_8010C300[i].unk4 = 0;
                    D_8010C300[i].unk8 = 0;
                }
            }
        } else {
            for (i = 0; i < 12; i++) {
                int key = D_800DDBEB[arg0 * 4] + 5;
                if (key == D_8010C390[i].note && key < 0x18) {
                    func_800C5B80(key);
                    D_8010C390[i].note = 0xFF;
                    D_8010C390[i].unk2 = 0;
                    D_8010C390[i].unk4 = 0;
                    D_8010C390[i].unk8 = 0;
                }
            }
        }
    }
}
