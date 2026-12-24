/* special_shot_on_touch - Decides what happens to a special shot in flight when the ball bounces or a player touches it: depending on the kind it loses its power and becomes a normal ball, or stays too strong and answers 1 so that the player is knocked over. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8 pad02[0x20 - 0x02];
    s32 z;
    s32 vz;
    s32 gravity;
    u8 pad2C[0xD0 - 0x2C];
    u8 unkD0;
    u8 kick;
    u8 unkD2;
    u8 padD3[0x100 - 0xD3];
} Obj;
extern Obj D_800F7D28[24];

int func_80075088();
int func_8004CD24();
void func_80045C30();
int func_80076C5C();

s32 func_80046084(u8 arg0) {
    s32 ret;
    u8 saved;
    u8 mode;
    s32 i;

    ret = 0;
    mode = D_800F7D28[23].kick;
    if (mode != 0x6A) {
        saved = D_800F7D28[23].unkD0;
        switch (mode) {
        case 0:
        case 4:
        case 0x1D:
            if (arg0 == 0x17) {
                D_800F7D28[23].kick = 0x6A;
                D_800F7D28[23].unkD2 = 0;
                if (D_800F7D28[23].z > 0xDA74) {
                    func_8004CD24(func_80075088() + 0x28000, 0x2000);
                    goto call;
                }
            } else {
                D_800F7D28[23].unkD2--;
                switch (D_800F7D28[23].unkD2) {
                case 0:
                    D_800F7D28[23].kick = 0x6A;
                    if (D_800F7D28[23].gravity == 0) {
                        func_8004CD24(0, 0x2000);
                    }
                    goto end;
                case 1:
                    break;
                case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
                    ret = 1;
                    goto end;
                default:
                    goto end;
                }
call:
                func_80045C30(saved);
            }
one:
            ret = 1;
            break;
        case 1:
        case 2:
        case 7:
            if (arg0 == 0x17) {
                func_8004CD24(D_800F7D28[23].vz, 0x2000);
            }
            func_80045C30(saved);
            D_800F7D28[23].kick = 0x6A;
            func_8004CD24(D_800F7D28[23].vz, 0x2000);
            func_80076C5C();
            break;
        case 6:
            if (D_800F7D28[23].unkD2 == 1) {
                if (arg0 == 0x17) {
                    D_800F7D28[23].unkD2 = 0;
                    D_800F7D28[23].kick = 0x6A;
                    func_8004CD24(func_80075088() + 0x28000, 0x2000);
                    ret = ((int (*)())func_80045C30)(saved);
                }
                goto one;
            }
        case 3:
        case 8:
        case 9:
        case 0xB:
        case 0xE:
        case 0x11:
        case 0x12:
        case 0x14:
        case 0x1B:
            D_800F7D28[23].kick = 0x6A;
            func_80045C30(saved);
            break;
        case 0x1A:
        case 0x1C:
            func_80045C30(arg0);
            break;
        case 0x10:
            for (i = 0; i < 22; i++) {
                D_800F7D28[i].flags &= ~0x400;
            }
            func_80045C30(arg0);
            break;
        }
    }
end:
    return ret;
}
