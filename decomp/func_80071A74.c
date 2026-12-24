/* special_fx_routine_get - Tells which of the 34 effect routines and which of its 3 versions plays for a special shot number (shot id / 3 and shot id mod 3). */
typedef signed char s8; typedef unsigned short u16;
typedef struct { s8 a; s8 b; } P;
extern P D_800D5A70[];
P special_fx_routine_get(u16 arg1) {
    return D_800D5A70[arg1];
}
