/* coord_set_rotation - Turns a 3D object's position frame to a given rotation, keeping where it is. */
typedef short s16; typedef int s32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 x0; MATRIX m; } S;
MATRIX *RotMatrix(void *, MATRIX *);
void coord_set_rotation(void *arg0, S *arg1) {
    MATRIX m;
    m.t[0] = arg1->m.t[0];
    m.t[1] = arg1->m.t[1];
    m.t[2] = arg1->m.t[2];
    RotMatrix(arg0, &m);
    arg1->x0 = 0;
    arg1->m = m;
}
