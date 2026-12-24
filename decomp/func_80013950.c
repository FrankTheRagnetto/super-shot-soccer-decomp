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

void bzero();
void PadInitDirect();
void PadSetAct();
void pad_buttons_default_set();
void pad_clear_history();
int PadInfoMode();
void PadSetMainMode();
void PadStartCom();

void pad_init(void)
{
    s32 i;
    s32 r;

    bzero(D_800F0EA0, 0x44);
    bzero(D_800F77B4, 6);
    PadInitDirect(D_800F0EA0, D_800F0EA0[1]);
    PadSetAct(0, D_800F77B4, 2);
    PadSetAct(0x10, &D_800F77B4[3], 2);
    i = 0;
    pad_buttons_default_set();
    D_800F958C = 0;
    do {
        pad_clear_history((u8)i);
        D_800F77BC[i] = D_800F0FB0[i] = D_800F0FA0[i] = D_800E97D8[i] = 0;
        D_800F0E98[i] = 0x8000;
        if (D_800F0EA0[i][0] == 0) {
            r = PadInfoMode(i << 4, 2, 0);
            D_800F7C40[i] = r;
            if (r != 0) {
                PadSetMainMode(i << 4, PadInfoMode(i << 4, 3, 0), 2);
            }
        }
        i++;
    } while (i < 2);
    D_800F0FA4[1] = 0;
    D_800F0FA4[0] = 0;
    D_800E974E = 0;
    PadStartCom();
}
