/* offside_player_involved - Checks the players caught offside and returns the first one who actually plays the ball, remembering his spot for the free kick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8 pad02[0x20 - 0x02];
    s32 z;
    u8 pad24[0x64 - 0x24];
    s32 unk64;
    u8 pad68[0x100 - 0x68];
} Obj;

typedef struct Pair { s32 a; s32 b; } Pair;

extern Obj D_800F7D28[24];
extern u32 D_800E9780[24];
extern u8 D_800F7908;
extern u8 D_800ECD28[];
extern s32 D_800F1018[][2];
extern s32 D_800F9548[2];
extern s32 D_800E9658;
extern s32 D_800F0E88;

int fixed_mul();

u8 offside_player_involved(void) {
    s32 z;
    u8 i;
    u8 *p;
    u8 k;

    if (D_800F7908 != 0) {
        z = D_800F7D28[23].z;
        for (i = 0; i < D_800F7908; i++) {
            p = &D_800ECD28[i];
            k = *p;
            if (!(D_800F7D28[k].flags & 0x2000) && D_800E9780[k] < 0x7A61
                && z < fixed_mul(z, D_800F7D28[k].unk64) + D_800F7D28[*p].z) {
                D_800F9548[0] = D_800F1018[i][0];
                D_800F9548[1] = D_800F1018[i][1];
                D_800F0E88 = D_800E9658;
                return *p;
            }
        }
    }
    return 0x1F;
}
