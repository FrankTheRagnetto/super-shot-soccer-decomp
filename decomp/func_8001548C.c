/* player_heads_refresh - After a substitution checks all 22 players on the pitch and reloads the head of each one who has changed, then redoes the players' looks. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 pad0[0x6A]; u8 unk6A; u8 pad6B[0x95]; } Obj;
extern u32 D_800F9AA0;
extern Obj D_800F7D28[];
extern u8 D_800F9AA8[];
extern u8 D_800F77C8;
void player_head_reload(u8, u16, u32);
void player_looks_setup(void);
s32 player_heads_refresh(void) {
    s32 ret;
    s32 n;
    u32 p;
    s32 i;
    u8 *q;
    Obj *o;
    ret = 0;
    n = 0x12;
    p = D_800F9AA0;
    o = D_800F7D28;
    q = D_800F9AA8;
    for (i = 0; i < 22; i++) {
        if (q[i] != o[i].unk6A) {
            q[i] = o[i].unk6A;
            player_head_reload(o[i].unk6A, n, p);
            D_800F77C8++;
            ret = 1;
        }
        p += 0x1194;
        n++;
    }
    player_looks_setup();
    return ret;
}
