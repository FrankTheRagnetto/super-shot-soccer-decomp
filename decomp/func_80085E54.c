/* keeper_ball_clear_of_attackers - Tells the goalkeeper whether no opposing attacker can get to or deflect the ball before it reaches him (-1), so he can commit to a dive; 0 means an attacker is close enough to play it. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    u8  pad06[0x100 - 0x06];
} Obj;

extern Obj D_800F7D28[24];
extern u32 D_800E9780[24];
extern u32 D_800F0F48[24];
extern s16 D_800F9560[24];
extern s16 D_800E9720[24];

u32 angle_diff();

s32 keeper_ball_clear_of_attackers(u8 team)
{
    u16 start;
    u16 i;

    start = 1;
    if (team < 11) {
        start = 12;
    }
    for (i = start; i < start + 10; i++) {
        if (((D_800F7D28[i].flags & 0xA000) == 0x8000 && D_800E9780[i] < 0x28F0A4)
            || D_800F0F48[i] < 0x28F0A4) {
            if (D_800E9780[i] < 0xB64) {
                return 0;
            }
            if (angle_diff(D_800F7D28[23].heading, D_800F9560[i]) < 0x78E) {
                if (D_800F0F48[i] <= 0x5C0A3) {
                    return 0;
                }
                if (D_800E9780[i] <= 0x378C8) {
                    return 0;
                }
                if (angle_diff(D_800F9560[i], D_800E9720[i]) > 0x400) {
                    return 0;
                }
            }
        }
    }
    return -1;
}
