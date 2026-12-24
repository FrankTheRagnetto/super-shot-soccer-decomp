/* cd_music_loop_check - Called by the CD drive while music plays: when the track runs past its end it jumps back to the start so the music loops (or pauses it if looping is off). */
typedef unsigned char u8; typedef short s16;
typedef struct { u8 minute; u8 second; u8 sector; u8 track; } CdlLOC;
extern s16 D_8010477C;
extern int D_80104780;
extern int D_80104784;
extern int D_80104790;
extern int D_80106FC0;
extern u8 D_8010715C;
int CdPosToInt(CdlLOC *);
void CdIntToPos(int, CdlLOC *);
void cd_command_retry(int, CdlLOC *, int);

void cd_music_loop_check(u8 arg0, u8 *arg1) {
    CdlLOC loc;
    int pos;
    u8 sec;
    if (arg0 == 1) {
        if (D_80104780 == 3) {
            sec = arg1[4];
            if (!(sec & 0x80)) {
                loc.second = sec;
                loc.minute = arg1[3];
                loc.sector = arg1[5];
                pos = CdPosToInt(&loc);
                if (pos >= D_80106FC0 && pos < D_80104790) {
                    D_8010715C = 2;
                }
                if (D_80104790 < pos || pos < D_80106FC0 - 300) {
                    if (D_80104784 == 1) {
                        CdIntToPos(D_80106FC0, &loc);
                        cd_command_retry(3, &loc, 0);
                        D_8010477C = 0;
                    } else {
                        cd_command_retry(9, 0, 0);
                    }
                }
            }
        }
    } else {
        CdIntToPos(D_80106FC0, &loc);
        cd_command_retry(3, &loc, 0);
    }
}
