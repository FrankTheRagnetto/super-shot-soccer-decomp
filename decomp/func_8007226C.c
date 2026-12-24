/* control_switch_loop_team0 - The never-ending background job that keeps choosing which team-0 player is under control, with the human rules if a controller drives the team and the computer rules otherwise. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 b[0x100]; } Obj;
extern s8 D_800F955C, D_800F955D;
extern u8 D_800E974C, D_800E974D;
extern Obj D_800F7D28[];
void func_80072460(); void func_80072CF0(); void func_800728B4(); void func_80073078(); void func_800149AC();
int func_8003E9E4(); int func_800402A4();

void func_8007226C(void) {
    while (1) {
        if (D_800F955C != -1) func_80072460();
        else func_80072CF0();
    }
}
void func_800722B4(void) {
    while (1) {
        if (D_800F955D != -1) func_800728B4();
        else func_80073078();
    }
}
void func_800722FC(void) {
    s32 n;
    Obj *o;
    while (1) {
        n = D_800E974C;
        o = &D_800F7D28[n];
        while (1) {
            if (D_800F955C != -1) {
                if (func_8003E9E4(o, n, 0, 0) == 1) break;
            } else {
                if (func_800402A4(o, n) == 1) break;
            }
            func_800149AC(1);
        }
    }
}
void func_8007239C(void) {
    s32 n;
    Obj *o;
    while (1) {
        n = D_800E974D;
        o = &D_800F7D28[n];
        while (1) {
            if (D_800F955D != -1) {
                if (func_8003E9E4(o, n, 1, 0) == 1) break;
            } else {
                if (func_800402A4(o, n) == 1) break;
            }
            func_800149AC(1);
        }
    }
}
