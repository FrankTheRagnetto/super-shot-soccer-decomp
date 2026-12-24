/* lineup_changes_apply - Applies the line-up changes a team has asked for: records each substitution, counts it, and rearranges the match squad in the new order. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 b[8]; } B8;
typedef struct { s8 a; s8 b; u8 pad; u8 c[20]; } E23;
extern E23 D_800FA258[];
typedef struct { u8 a[3]; u8 b[4]; } E7;
extern E7 D_800FA288[];
extern B8 D_800FA338[][20];
extern B8 D_800FA1B8[20];
u8 lineup_slot_player(s32, u8);
s32 lineup_is_outfield_starter(s32, s32);
s32 lineup_find_player(s32, s32);
void substitution_record(s32, u8, u8);

void lineup_changes_apply(s32 arg0) {
    s32 buf[24];
    s32 k;
    s32 i;
    s32 n;
    s32 cnt;
    s8 x;
    s8 y;

    y = D_800FA258[arg0].b;
    x = D_800FA258[arg0].a;
    if (x == 1) {
        if (y == 1) {
            cnt = 0;
            if (D_800FA258[arg0].c[0] != 0) {
                buf[12] = lineup_slot_player(arg0, lineup_find_player(arg0, 0));
                buf[0] = lineup_slot_player(arg0, lineup_find_player(arg0, 0x13));
                substitution_record(arg0, buf[0], buf[12]);
                cnt = 1;
            }
            k = 0;
            for (i = 1; i < 11; i++) {
                if (lineup_is_outfield_starter(arg0, i) == -1) {
                    buf[12 + k++] = lineup_slot_player(arg0, lineup_find_player(arg0, i));
                }
            }
            n = 0;
            for (i = 11; i < 19; i++) {
                if (lineup_is_outfield_starter(arg0, i) == 0) {
                    buf[n++] = lineup_slot_player(arg0, lineup_find_player(arg0, i));
                }
            }
            cnt += n;
            if (n > 0) {
                for (i = 0; i < n; i++) {
                    substitution_record(arg0, buf[i], buf[i + 12]);
                }
            }
            D_800FA288[arg0].b[0] += cnt;
        }
        for (i = 0; i < 20; i++) {
            D_800FA1B8[i] = D_800FA338[arg0][i];
        }
        for (i = 0; i < 20; i++) {
            D_800FA338[arg0][i] = D_800FA1B8[D_800FA258[arg0].c[i]];
        }
        for (i = 19; i >= 0; i--) {
            D_800FA258[arg0].c[i] = i;
        }
        D_800FA258[arg0].a = 0;
    }
    D_800FA258[arg0].b = 1;
}
