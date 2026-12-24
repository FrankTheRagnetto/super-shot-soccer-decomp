/* ai_path_to_keeper_clear - Tells a computer player with the ball whether he is near enough to the opposing goalkeeper and nobody stands in between, i.e. he has a free run at goal. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern u32 D_800EC598[][22];
extern u16 D_800F7D28[];
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];
int SquareRoot0_v3();
int fixed_mul();
int angle_between_objects();
int angle_diff();

s32 ai_path_to_keeper_clear(s32 arg0, u8 arg1)
{
    u16 i;
    s32 d;
    s32 v;

    i = 0;
    if (arg1 < 11) {
        i = 11;
    }
    if (D_800EC598[arg1][i] > 0x71B8E3) {
        return -1;
    }
    d = fixed_mul(SquareRoot0_v3(D_800EC598[arg1][i]) << 12, 0xB33) >> 12;
    v = angle_between_objects(arg0, i);
    d = d * d;
    for (i = 0; i < 22; i++) {
        if ((D_800F7D28[i * 0x80] & 0xA000) != 0x8000) {
            continue;
        }
        if (i == 0) {
            continue;
        }
        if (i == 11) {
            continue;
        }
        if (i == arg1) {
            continue;
        }
        if (D_800E9780[i] < (u32)d) {
            if ((s16)angle_diff(v, D_800F9560[i]) >= 0x556) {
                return -1;
            }
        }
    }
    return 0;
}
