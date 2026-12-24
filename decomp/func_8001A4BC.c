/* stub_return_zero - Does nothing and always answers 0 (a left-over check called from many player moves). */
typedef unsigned char u8;
extern u8 D_800E9621;
extern u8 D_8010C538[];
extern u8 D_800FA298[];
extern u8 D_800FA288[];
extern int D_8010C558[];
extern u8 D_800E971C;
extern u8 D_800E971E;
extern u8 D_800F9550;
int stub_return_zero(void) {
    return 0;
}
int save_data_pack(u8 *dst) {
    int i;
    int n;
    u8 *src;
    if (D_800E9621 == 1) {
        src = D_8010C538;
        for (i = 0; i < 20; i++) {
            *dst++ = *(src + i);
        }
        n = 0x17;
    } else {
        src = D_800FA298;
        for (i = 0; i < 0xA0; i++) {
            *dst++ = *(src + i);
        }
        src = D_800FA288;
        for (i = 0; i < 0xE; i++) {
            *dst++ = *(src + i);
        }
        n = 0x11;
        *dst++ = D_800E971C;
        *dst++ = D_800E971E;
        *dst++ = D_800F9550;
        for (i = 0; i < 16; i++) {
            *dst++ = D_8010C558[i];
        }
    }
    return n & 0x14;
}
