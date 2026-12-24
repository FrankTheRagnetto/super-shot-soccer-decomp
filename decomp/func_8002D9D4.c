/* replay_last_special_ids - Left-over code never used by the game: would read from the newest replay frame which special shot each team had running. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
extern char *D_800FBE70;
void replay_last_special_ids(int *a0, int *a1) {
    unsigned short idx;
    int i;
    char *p;
    char pad[8];
    if (idx == 0) i = 0x77; else i = (unsigned short)(idx - 1);
    p = D_800FBE70 + (i * 0x180 + 2) + 0x170;
    *a0 = *(unsigned char *)(p + 0xC);
    a1[1] = *(signed char *)(p + 0xD);
}
