/* text_draw_plain - Writes a line of text on screen at x,y in normal colour. */
typedef short s16; typedef int s32;
void text_draw(s32, s32, s32, s32, s32, s32);
void text_draw_plain(s16 arg0, s16 arg1, s32 arg2) {
    text_draw(arg0, arg1, arg2, 0x80, 0x80, 0x80);
}
