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
    s32 ret = 0;
    s32 n = 0x12;
    u32 p = D_800F9AA0;
    s32 i;
    u8 c;
    u32 t;
    u32 k;
    Obj *o;
    u8 *q;
    s32 j;
    for (i = 0; i < 22; i++) {
        q = &D_800F9AA8[i];
        o = &D_800F7D28[i];
        if (*q != o->unk6A) {
            *q = o->unk6A;
            player_head_reload(o->unk6A, n, p);
            k = (u32)D_800F9AA8;
            k = (u32)D_800F7D28;
            ret = 1;
            k = D_800F77C8 + 1;
            D_800F77C8 = k;
        }
        p += 0x1194;
        n++;
    }
    player_looks_setup();
    return ret;
}
