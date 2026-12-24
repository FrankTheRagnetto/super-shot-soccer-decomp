/* fx_timer_tick - Moves an effect's frame counter forward by one, unless the effect is frozen. */
typedef unsigned char u8; typedef unsigned short u16;
int special_fx_is_frozen(u8);
void fx_timer_tick(u16 *arg0, u8 arg1) {
    if (special_fx_is_frozen(arg1) == 0) {
        (*arg0)++;
    }
}
/* second function at 8005986C, merged into fx_timer_tick by the split */
