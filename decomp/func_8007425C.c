/* control_mark_both - Marks the currently controlled player of each team as human-driven and wires him to his controller. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags;      /* 0x00 */
    u8 unk2;
    s8 unk3;        /* 0x03 */
    u8 pad4[0xFC];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_800E974C;
extern u8 D_800E974D;
extern s8 D_800F955C;
extern s8 D_800F955D;

void control_mark_both(void) {
    if (D_800E974C < 23) {
        D_800F7D28[D_800E974C].unk3 = 8;
        if (D_800F955C != -1) {
            D_800F7D28[D_800E974C].flags &= 0xFFF8;
            D_800F7D28[D_800E974C].flags |= (s8)(D_800F955C | 4);
        }
    }
    if (D_800E974D < 23) {
        D_800F7D28[D_800E974D].unk3 = 8;
        if (D_800F955D != -1) {
            D_800F7D28[D_800E974D].flags &= 0xFFF8;
            D_800F7D28[D_800E974D].flags |= (s8)(D_800F955D | 4);
        }
    }
}
