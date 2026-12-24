/* value_step_to_target - Moves a value by its speed each call and, if asked, stops exactly on the target when it is reached or passed. */
typedef unsigned char u8; typedef int s32;

void value_step_to_target(s32 *pos, s32 *vel, s32 *tgt, u8 snap) {
    s32 old, new, t;

    if (*vel != 0) {
        old = *pos;
        *pos = new = old + *vel;
        if (snap) {
            t = *tgt;
            if ((t < old) ? (t < new) : (new < t)) {
                return;
            }
            *pos = t;
            *vel = 0;
        }
    }
}
