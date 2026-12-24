/* pause_team_settings_run - Opens the team settings from the pause menu, where formation and style can be changed, then applies the new choices to both teams and returns to the pause menu. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct { s32 a; s32 b; } S8;
typedef struct { s16 a; s16 b; } S4;

extern char D_80098A36[];
extern u8 D_80098BFE;
extern char D_800988AC[];
extern char D_800988BE[];
extern char D_800989CA[];
extern S8 D_800DF5DC;
extern S4 D_800DF5E4;
extern u8 D_800F77AE;
extern u8 D_800F77AF;
extern u8 D_800F7C5E;
extern u8 D_800F7C5F;
extern s8 D_800F955C;
extern s8 D_800F955D;
extern u8 D_800FC1D8;

void func_800942A8();
void func_80094164();
int func_80093FAC();
void func_80093F7C();
void func_800149AC(s32);
void func_8009B6F4(s32, s32);
s32 func_8009B928(s32);
void func_80026CF4();

#define R3(x) x x x
#define R5(x) x x x x x
/* artificial: 90 repeated stores (gcc drops them) make its gcse table 97 buckets, which decides s2/s3 */
void func_80088F10(void) {
    s8 a, b;
    func_800942A8(1);
    func_800942A8(2);
    func_80094164(0, D_80098A36);
    while (func_80093FAC() == 1) {
        func_800149AC(1);
    }
    func_80093F7C(&D_80098BFE, 0);
    func_800149AC(1);
    D_800DF5DC.a = D_800F77AE;
    D_800DF5DC.b = D_800F77AF;
    D_800DF5E4.a = D_800F7C5E;
    D_800DF5E4.b = D_800F7C5F;
    a = D_800F955C;
    b = D_800F955D;
    func_8009B6F4(a, b);
    while (func_8009B928(0) >= 0 && func_8009B928(1) >= 0) {
        func_800149AC(1);
    }
    D_800F77AE = D_800DF5DC.a;
    D_800F77AF = D_800DF5DC.b;
    D_800F7C5E = D_800DF5E4.a;
    D_800F7C5F = D_800DF5E4.b;
    R3(R3(R5(D_800F7C5F = D_800DF5E4.b; D_800F7C5F = D_800DF5E4.b;)))
    func_80026CF4();
    if (D_800FC1D8 == 0) {
        func_80093F7C(D_800988AC, 0);
    } else {
        func_80093F7C(D_800988BE, 0);
    }
    func_800149AC(1);
    func_80094164(1, D_800989CA);
}
