/* players_body_scale_set - Builds each player's body-size scaling (width and height) so tall, short, thin or stocky players look different on the pitch. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    u8 pad[0x60];
    s16 unk60;
    s16 pad62;
    s16 unk64;
    u8 pad66[0x100 - 0x66];
} Unk800F7D28;
typedef struct {
    s16 unk0;
    s16 pad2[3];
    s16 unk8;
    s16 padA[3];
    s16 unk10;
    s16 pad12[7];
} Unk800D0CF8;
extern Unk800F7D28 D_800F7D28[];
extern Unk800D0CF8 D_800D0CF8[];

void players_body_scale_set(void) {
    Unk800F7D28 *src = D_800F7D28;
    Unk800D0CF8 *dst = D_800D0CF8;
    s32 i;

    for (i = 21; i >= 0; i--) {
        dst->unk0 = dst->unk10 = src->unk60;
        dst->unk8 = src->unk64;
        src++;
        dst++;
    }
}
