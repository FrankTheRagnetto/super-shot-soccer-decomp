/* fx_model_piece_init - Prepares a 3D-model piece of special-shot effect kind 1: sets its start frame and picks the model slot of the team that fired (0x10 home, 0x11 away). */
typedef unsigned char u8; typedef int s32; typedef unsigned short u16;
typedef struct { char pad[0x6C]; u16 x6C; u8 x6E; } S;
void fx_model_piece_init(S *arg0, u16 arg1, s32 arg2, u8 arg3) {
    arg0->x6C = arg1;
    if (arg3 == 1) {
        arg0->x6E = 0x10;
    } else {
        arg0->x6E = 0x11;
    }
}
