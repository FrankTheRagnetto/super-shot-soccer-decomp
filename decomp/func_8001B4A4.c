/* star_players_pick - For each human team finds the star player who owns its first personal special shot, if he is on the pitch, so he can be shown with his own marker. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800F0EE4;
extern u8 D_800F0E9C;
extern s8 D_800F955C;
extern s8 D_800F955D;
extern u16 D_800E971C;
extern u16 D_800E971E;
extern u8 D_800DBEEC[][7][2];
int squad_find_starter(int, int);
int player_off_status_get(int);
void star_players_pick(void) {
    s32 n;
    s32 i;
    s32 k;
    D_800F0E9C = D_800F0EE4 = 0x1F;
    if (D_800F955C != -1) {
        k = D_800E971C;
        for (i = 0; i < 7; i++) {
            if (D_800DBEEC[k][i][0] != 0x6A) {
              u8 b = D_800DBEEC[k][i][1];
              if (b != 0x16) {
                n = squad_find_starter(0, b);
                if (n < 11) {
                    if (player_off_status_get(n) == 0) {
                        D_800F0E9C = n;
                    }
                }
                break;
              }
            }
        }
    }
    if (D_800F955D != -1) {
        k = D_800E971E;
        for (i = 0; i < 7; i++) {
            if (D_800DBEEC[k][i][0] != 0x6A) {
              u8 b = D_800DBEEC[k][i][1];
              if (b != 0x16) {
                n = squad_find_starter(1, b);
                if (n < 11) {
                    n += 11;
                    if (player_off_status_get(n) == 0) {
                        D_800F0EE4 = n;
                    }
                }
                break;
              }
            }
        }
    }
}
