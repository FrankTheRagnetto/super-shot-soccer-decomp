/* shotfx_spin_pair_init_unused - Sets to zero the counter of a small effect record; it appears to be the reset of the leftover pair of spinning 3D pieces, and no caller was found. (name and description are a best reading, not yet confirmed) */
typedef short s16;
void func_8005E084(s16 *arg0) {
    arg0[6] = 0;
}
