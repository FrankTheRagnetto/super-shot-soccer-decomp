/* debug_cheat_task - Developer cheat loop left in the game: buttons fill both special-shot gauges, add goals, jump the match clock or pause tasks. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u16 held; u16 pressed; } Pad;
typedef struct { s32 x; s32 y; } Pos;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
extern s16 D_800F0FAE;
extern Pad D_800F0FB0;
extern Pad D_800F77BC;
extern Pos D_800FC368;
void task_set_sleep(s32 a, s32 b);
void task_sleep(s32 a);

void debug_cheat_task(void) {
    while (1) {
        if (D_800F0FB0.pressed & 1) {
            D_800FC368.x = 0x64000;
            D_800FC368.y = 0x64000;
        }
        if ((D_800F77BC.pressed & 5) == 5) {
            if (D_800F0FB0.pressed & 0x20) {
                D_800F0E90++;
            }
            if (D_800F0FB0.pressed & 0x80) {
                D_800F0E92++;
            }
            if (D_800F0FB0.pressed & 0x10) {
                D_800F0FAE = 0x3200;
            }
        }
        if (D_800F0FB0.pressed & 2) {
            task_set_sleep(0x10, 900);
            task_set_sleep(0x1B, 900);
        }
        task_sleep(1);
    }
}
void stub_800926D8(void) { }
