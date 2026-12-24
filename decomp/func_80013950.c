/* pad_init - Starts up both controllers at boot (clears their buffers, turns on vibration where present, starts reading them). */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

extern u8 D_800F0EA0[2][0x22];
extern u8 D_800F77B4[6];
extern u16 D_800F958C;
extern s32 D_800F7C40[2];
extern u16 D_800F77BC[2];
extern u16 D_800E97D8[2];
extern u16 D_800F0FA0[2];
extern u16 D_800F0FB0[2];
extern u16 D_800F0E98[2];
extern u8 D_800F0FA4[2];
extern u16 D_800E974E;

void func_800A0F68();
void func_800C09E8();
void func_800C0318();
void func_80013864();
void func_80013B70();
int func_800C06F8();
void func_800C04C8();
void func_800C08D8();

void func_80013950(void)
{
    s32 i;
    s32 r;

    func_800A0F68(D_800F0EA0, 0x44);
    func_800A0F68(D_800F77B4, 6);
    func_800C09E8(D_800F0EA0, D_800F0EA0[1]);
    func_800C0318(0, D_800F77B4, 2);
    func_800C0318(0x10, &D_800F77B4[3], 2);
    i = 0;
    func_80013864();
    D_800F958C = 0;
    do {
        func_80013B70((u8)i);
        D_800F77BC[i] = D_800F0FB0[i] = D_800F0FA0[i] = D_800E97D8[i] = 0;
        D_800F0E98[i] = 0x8000;
        if (D_800F0EA0[i][0] == 0) {
            r = func_800C06F8(i << 4, 2, 0);
            D_800F7C40[i] = r;
            if (r != 0) {
                func_800C04C8(i << 4, func_800C06F8(i << 4, 3, 0), 2);
            }
        }
        i++;
    } while (i < 2);
    D_800F0FA4[1] = 0;
    D_800F0FA4[0] = 0;
    D_800E974E = 0;
    func_800C08D8();
}
