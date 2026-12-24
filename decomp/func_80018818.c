/* group_result_grid - Gives the whole result grid of the first group; nothing in the game calls it. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    s32 unk0;
    s32 ids[8];
    u8 tbl[8][8];
} Tbl;
Tbl *func_80017F64(void);

u8 *func_80018818(void) {
    Tbl *t = func_80017F64();
    if (t == NULL) {
        return NULL;
    }
    return &t->tbl[0][0];
}
