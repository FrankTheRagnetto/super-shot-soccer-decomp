/* star_markers_draw_unused - Unused leftover: would draw a marker over each human team's special-shot star player, raised when the star is the player being controlled. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj { u16 flags; u8 pad[0x100 - 2]; } Obj;
extern Obj D_800F7D28[24];
extern s8 D_800F955C, D_800F955D;
extern u8 D_800F0E9C, D_800F0EE4, D_800E974C, D_800E974D;
extern s32 D_800FB4E0[], D_800FB4E8[];
void clamp_screen_point(s32 *, s16 *);
void marker_sprite_draw(s32, s32, s32, s32);

void star_markers_draw_unused(void)
{
    s16 pos[2];

    if (D_800F955C != -1 && D_800F0E9C != 0x1F && !(D_800F7D28[D_800E974C].flags & 0x400)) {
        clamp_screen_point(D_800FB4E0, pos);
        if (D_800F0E9C == D_800E974C) {
            marker_sprite_draw(0, pos[0], pos[1] - 0x14, 1);
        } else {
            marker_sprite_draw(0, pos[0], pos[1], 0);
        }
    }
    if (D_800F955D != -1 && D_800F0EE4 != 0x1F && !(D_800F7D28[D_800E974D].flags & 0x400)) {
        clamp_screen_point(D_800FB4E8, pos);
        if (D_800F0EE4 == D_800E974D) {
            marker_sprite_draw(1, pos[0], pos[1] - 0x14, 1);
        } else {
            marker_sprite_draw(1, pos[0], pos[1], 0);
        }
    }
}
