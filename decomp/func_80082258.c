/* keeper_hold_choose_kick_task - While the goalkeeper holds the ball, waits up to 3 seconds for the human to choose a pass, kick or keeper special throw (then lets him charge its power), or for a computer keeper waits for the players to settle and picks the long kick. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef struct { u16 flags; u8 pad2[0x7E]; s16 unk80; u8 pad82[0x7E]; } Player;
extern Player D_800F7D28[];
extern u8 D_80102BA8;
extern u8 D_80102BA9;
int pad_direction_or_facing(Player *);
int pad_read_set_piece_command(Player *, u8, int, u8 *, int);
void task_sleep(int);
void kick_power_hold_frame(Player *, int);
void wait_players_settle(Player *, u8);
void task_exit(void);

void keeper_hold_choose_kick_task(u8 arg0) {
    Player *p = &D_800F7D28[arg0];
    int found = 0;
    u16 i;
    int r;
    u8 sp18;
    if (p->flags & 4) {
        for (i = 0; i < 0xB4; i++) {
            int v = pad_direction_or_facing(p);
            p->unk80 = v;
            r = pad_read_set_piece_command(p, arg0, 3, &sp18, v);
            if (r != 0) {
                found = 1;
                D_80102BA8 = r;
                D_80102BA9 = sp18;
                break;
            }
            task_sleep(1);
        }
        if (found == 1) {
            i = 0;
            do {
                kick_power_hold_frame(p, r);
                i++;
            } while (i < 0x10);
            goto end;
        }
    } else {
        wait_players_settle(p, arg0);
    }
    D_80102BA8 = 3;
end:
    task_exit();
}
