/* goal_list_add - Adds the goal just scored to the match records: the team's goals for the period, the goal list with the running score (up to 32 goals) and, unless it was carried in, takes it off the scorer's missed-shot tally. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 team; u8 who; u8 kind; u8 c; u8 d; u8 e; u8 f; u8 pad; s32 time; } Ev;
typedef struct { u8 team; u8 who; u8 e; u8 f; u8 c; u8 d; u8 s0; u8 s1; s32 time; } Rec;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
extern u8 D_800F0E96;
extern u8 D_8010C598[][5];
extern Rec D_8010C5A8[];
extern u8 D_8010C738[][20];
extern Ev D_8010C768;
extern u8 D_8010C774;

void goal_list_add(void) {
    u16 score[2];

    score[0] = D_800F0E90;
    score[1] = D_800F0E92;
    D_8010C598[D_8010C768.team][D_800F0E96]++;
    if (D_8010C774 < 0x20) {
        D_8010C5A8[D_8010C774].team = D_8010C768.team;
        D_8010C5A8[D_8010C774].who = D_8010C768.who;
        D_8010C5A8[D_8010C774].e = D_8010C768.e;
        D_8010C5A8[D_8010C774].f = D_8010C768.f;
        D_8010C5A8[D_8010C774].c = D_8010C768.c;
        D_8010C5A8[D_8010C774].d = D_8010C768.d;
        D_8010C5A8[D_8010C774].time = D_8010C768.time;
        score[D_8010C768.team]++;
        D_8010C5A8[D_8010C774].s0 = score[0];
        D_8010C5A8[D_8010C774].s1 = score[1];
        if (D_8010C768.kind != 3) {
            if (D_8010C738[D_8010C768.team][D_8010C768.who] != 0) {
                D_8010C738[D_8010C768.team][D_8010C768.who]--;
            }
        }
        D_8010C774++;
    }
}
