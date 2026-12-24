/* stadium_flags_init - Puts the ten waving flags in their places around the stadium and gives each a random starting point and waving speed. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: The label `top:` with `m = (MATRIX *)&&top;` just above it (the address of a label, a GNU C extension; the value is never used), and the `do { ... } while (0)` wrapped around the first two loops.
   Why: Without them 84 of the 96 words come out identical: gcc moves part of the register saves away from the start of the function. They stay together, as in the original, only with the label kept alive and the two loops inside the do-while. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct { s32 unk0; s32 unk4; void *unk8; u8 padC[0xC]; } E98A0;
typedef struct { s32 x; s32 y; s32 z; s16 rx; s16 ry; s32 pad; } DB420;

extern E98A0 D_800E98A0[];
extern void *D_800FA600[];
extern MATRIX D_800FA4B8[];
extern DB420 D_800DB420[][10];
extern u16 D_800FA630[];
extern u16 D_800FA648[];
void *model_vertex_table_get(void *);
void matrix_set_translation(MATRIX *, VECTOR *);
void RotMatrix_gte(SVECTOR *, MATRIX *);
int RotMatrixY(s32, MATRIX *);
u8 rand_byte(void);
void stadium_flags_visibility_reset(void);

void stadium_flags_init(void)
{
    SVECTOR sv;
    VECTOR v;
    MATRIX *m;
    s32 i;
    s32 n;
    E98A0 *e;
    void *p;

    m = (MATRIX *)&&top;
top:
    do {
    for (i = 0, e = D_800E98A0; i < 10; e++, i++) {
        D_800FA600[i] = model_vertex_table_get(e->unk8);
    }
    n = 0;
    for (i = 0; i < 10; i++) {
        m = &D_800FA4B8[i];
        v.vx = D_800DB420[n][i].x;
        v.vy = D_800DB420[n][i].y;
        v.vz = D_800DB420[n][i].z;
        matrix_set_translation(m, &v);
        sv.vx = D_800DB420[n][i].rx;
        sv.vy = sv.vz = 0;
        RotMatrix_gte(&sv, m);
        sv.vy = D_800DB420[n][i].ry;
        RotMatrixY(sv.vy, m);
    }
    } while (0);
    for (i = 0; i < 10; i++) {
        D_800FA630[i] = rand_byte() << 7;
        D_800FA648[i] = ((rand_byte() >> 2) & 0xFF) + 0x100;
    }
    stadium_flags_visibility_reset();
}
