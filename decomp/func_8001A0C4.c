/* lineup_subs_used_count - Counts how many substitutions a team has used, including those asked for but not yet made. */
typedef unsigned char u8; typedef signed char s8;
typedef struct { u8 pad[3]; u8 x[0x14]; } T;
typedef struct { u8 pad[3]; s8 bonus; u8 pad2[3]; } U;
extern T D_800FA258[];
extern U D_800FA288[];
int lineup_subs_used_count(int n) {
    int i;
    int count = 0;
    for (i = 11; i < 20; i++) {
        if (D_800FA258[n].x[i] < 11) {
            count++;
        }
    }
    return count + D_800FA288[n].bonus;
}
