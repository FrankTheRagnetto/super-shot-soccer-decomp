/* stadium_flags_draw - Each frame draws the stadium flags that are visible and far enough from the camera, swaying and rippling in the wind. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 vx, vy, vz; } SV;
typedef struct { s16 vx, vy, vz, pad; } SV8;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { u8 pad[8]; s32 unk8; u8 pad2[0x18 - 0xC]; } Ent18;

extern s8 D_800FA628;
extern s8 D_800FA4A8[];
extern MATRIX D_800FA4B8[];
extern MATRIX D_800FBE18;
extern u16 D_800FA630[];
extern u16 D_800FA648[];
extern SV D_800DB4E8[];
extern u16 D_800DB98C;
extern Ent18 D_800E98A0[];
extern MATRIX D_800FB4C0;
extern s32 D_800F0FA8;
extern u8 D_800ECE78[][0x2000];

void matrix_set_translation();
int matrix_compose_gte();
void RotMatrixZYX_gte();
void gte_set_matrix();
void matrix_position_get();
void point_project_to_screen();
void model_draw_all();
void flag_cloth_wave();

void stadium_flags_draw(s32 arg0) {
    SV8 out;
    SV rot;
    s32 v[3];
    Ent18 *e;
    u16 i;
    u16 a;
    u32 hi;

    if (D_800FA628 != 0) {
        v[2] = 0;
        v[1] = 0;
        v[0] = 0;
        matrix_set_translation((MATRIX *)0x1F800020, v);
        e = D_800E98A0;
        for (i = 0; i < 10; e++, i++) {
            if (D_800FA4A8[i] == 1) {
                matrix_compose_gte(&D_800FBE18, &D_800FA4B8[i], (MATRIX *)0x1F800000);
                a = D_800FA630[i];
                hi = a >> 8;
                rot.vx = D_800DB4E8[hi].vx;
                rot.vy = D_800DB4E8[hi].vy;
                rot.vz = D_800DB4E8[hi].vz;
                RotMatrixZYX_gte(&rot, (MATRIX *)0x1F800020);
                matrix_compose_gte((MATRIX *)0x1F800000, (MATRIX *)0x1F800020, (MATRIX *)0x1F800040);
                gte_set_matrix((MATRIX *)0x1F800040);
                matrix_position_get((MATRIX *)0x1F800040, &D_800FB4C0);
                point_project_to_screen(&D_800FB4C0, &out, D_800F0FA8);
                if (out.vz >= 0x1556) {
                    model_draw_all(D_800ECE78[arg0], arg0, e->unk8, 0xB);
                    flag_cloth_wave(i, hi);
                    a = a + D_800FA648[i];
                    if (D_800DB98C <= a) {
                        a = a - D_800DB98C;
                    }
                    D_800FA630[i] = a;
                }
            }
        }
    }
}
