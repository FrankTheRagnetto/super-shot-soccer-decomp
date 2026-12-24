/* lineup_undo_pending_move - When a player is sent off while a line-up change from the pause menu is still waiting to be applied, puts the player who was in that place back so the pending swap does not use the sent-off man. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Ent {
    s8 active;
    u8 pad1[2];
    u8 list[20];
} Ent;

extern Ent D_800FA258[];

void lineup_undo_pending_move(s32 arg0, u8 arg1) {
    s32 i;
    s32 j;
    u8 tmp;

    if (D_800FA258[arg0].active == 1) {
        if (arg1 != D_800FA258[arg0].list[arg1]) {
            for (i = 0; i < 20; i++) {
                if (arg1 == D_800FA258[arg0].list[i]) {
                    break;
                }
            }
            j = i;
            for (i = 0; i < 20; i++) {
                if (j == D_800FA258[arg0].list[i]) {
                    break;
                }
            }
            tmp = D_800FA258[arg0].list[j];
            D_800FA258[arg0].list[j] = D_800FA258[arg0].list[i];
            D_800FA258[arg0].list[i] = tmp;
        }
    }
}
