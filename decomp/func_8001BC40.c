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

void func_80075EBC();
int func_80075F1C();
void RotMatrixZYX_gte();
void func_80075ED8();
void func_80075DB8();
void func_80075E38();
void func_8001C0D0();
void func_8001BE50();

void func_8001BC40(s32 arg0) {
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
        func_80075EBC((MATRIX *)0x1F800020, v);
        e = D_800E98A0;
        for (i = 0; i < 10; e++, i++) {
            if (D_800FA4A8[i] == 1) {
                func_80075F1C(&D_800FBE18, &D_800FA4B8[i], (MATRIX *)0x1F800000);
                a = D_800FA630[i];
                hi = a >> 8;
                rot.vx = D_800DB4E8[hi].vx;
                rot.vy = D_800DB4E8[hi].vy;
                rot.vz = D_800DB4E8[hi].vz;
                RotMatrixZYX_gte(&rot, (MATRIX *)0x1F800020);
                func_80075F1C((MATRIX *)0x1F800000, (MATRIX *)0x1F800020, (MATRIX *)0x1F800040);
                func_80075ED8((MATRIX *)0x1F800040);
                func_80075DB8((MATRIX *)0x1F800040, &D_800FB4C0);
                func_80075E38(&D_800FB4C0, &out, D_800F0FA8);
                if (out.vz >= 0x1556) {
                    func_8001C0D0(D_800ECE78[arg0], arg0, e->unk8, 0xB);
                    func_8001BE50(i, hi);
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
