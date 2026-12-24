/* player_yellow_card - Shows a player a card after a foul: a first card is just recorded (at most 5 booked players per team); a second card sends him off, using one of the team's 3 allowed sending-offs. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 b0, b1, b2, b3, b4; s8 b5; u8 b6, b7; } Slot;
typedef struct { u8 b0, b1, b2, b3; s8 b4; u8 b5, b6; } Side;
extern Slot D_800FA338[2][20];
extern Side D_800FA288[2];
void lineup_undo_pending_move(int, u8);

s32 player_yellow_card(u8 p)
{
    s32 idx;
    s32 team;
    s32 ret;
    s32 i;
    s32 n;

    if (p < 11) {
        team = 0;
        idx = p;
    } else {
        team = 1;
        idx = p - 11;
    }
    ret = 0;
    if (D_800FA338[team][idx].b5 == 0) {
        n = 0;
        for (i = 0; i < 20; i++) {
            if (D_800FA338[team][i].b5 != 0) {
                n++;
            }
        }
        if (n < 5) {
            D_800FA338[team][idx].b5 = 1;
            D_800FA288[team].b5++;
            ret = 1;
        }
    } else if (D_800FA288[team].b4 < 3) {
        D_800FA338[team][idx].b5 = 2;
        D_800FA338[team][idx].b4 = 1;
        D_800FA288[team].b4++;
        D_800FA288[team].b5++;
        D_800FA338[team][idx].b3 = 2;
        lineup_undo_pending_move(team, idx);
        ret = 2;
    }
    return ret;
}
