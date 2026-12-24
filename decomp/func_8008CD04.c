/* archive_entry_info_get - Looks up where a numbered file starts inside the game's big data file and how long it is. */
typedef unsigned short u16; typedef int s32;
typedef struct { s32 a, b; } Pair;
extern u16 D_80104F9C;
extern Pair D_80104FD0[];
void SystemError(s32, s32);

Pair *archive_entry_info_get(Pair *ret, u16 i) {
    Pair p; /* unused: only reproduces the 0x28 frame */
    Pair *q;

    if (i >= D_80104F9C) {
        SystemError(0x43, 2);
    }
    q = D_80104FD0;
    q += i;
    ret->a = q->a;
    ret->b = q->b;
    return ret;
}
