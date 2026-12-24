/* league8_init - Sets up a single 8-team league, putting the player's team at a random place if it is not already in the list. */
extern unsigned char D_800D08AC[8][8];
extern void groups_init(int, int);
extern int group_get(int);
extern int rand(void);

void league8_init(int arg0, int *arg1)
{
    int found;
    int *dst;
    int i;
    int j;
    int r;

    found = 0;
    groups_init(1, 8);
    r = group_get(0);
    if (r == 0) return;
    dst = (int *)(r + 4);
    if (arg1 != 0) {
        int *p = dst;
        int *q = arg1;
        i = 7;
        do {
            if (*q == arg0) found = 1;
            *p = *q; p++; q++;
        } while (--i >= 0);
    } else {
        for (i = 0; i < 8; i++) {
            if (i == arg0) found = 1;
            dst[i] = i;
        }
    }
    if (!found) {
        r = rand() % 8;
        if (r < 0) r = -r;
        *(int *)((char *)dst + (r << 2)) = arg0;
        arg1[r] = arg0;
    }
    for (i = 0; i < 8; i++) {
        for (j = i; j < 8; j++) {
            D_800D08AC[j][i] = D_800D08AC[i][j];
        }
    }
}
