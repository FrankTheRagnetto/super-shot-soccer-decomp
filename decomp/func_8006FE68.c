/* fx_blackout_init - Prepares the 'stadium goes black' moment of special-shot effect kind 7 by setting its start frame and marking it not yet done. */
typedef int s32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u16 t; u8 f; } O;
typedef struct { u16 a, b; } L;
void fx_blackout_init(O *arg0, u16 arg1) {
    arg0->t = arg1;
    arg0->f = 0;
}
