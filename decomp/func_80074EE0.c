/* mem_compare_n_unused - Checks whether two texts are the same for up to a given number of letters, stopping at the end of the first one (0 = same, -1 = different); a general helper that the finished game never calls. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

void func_80074D6C(u8 *src, u8 *dst, u32 n) {
    u32 a;
    u32 b;

    a = (u32)src & 3;
    b = (u32)dst & 3;
    if (a == b && n > 0x10) {
        if (b != 0) {
            do {
                a = (a + 1) & 3;
                *dst++ = *src++;
                n--;
            } while (a != 0);
        }
        b = n >> 2;
        for (a = 0; a < b; a++) {
            *(u32 *)dst = *(u32 *)src;
            src += 4;
            dst += 4;
        }
        n -= b * 4;
        if (n == 0) {
            return;
        }
        for (a = 0; a < n; a++) {
            *dst++ = *src++;
        }
    } else {
        for (a = 0; a < n; a++) {
            *dst++ = *src++;
        }
    }
}

void func_80074E3C(u8 *dst, u32 n) {
    u32 a;
    u32 w;
    u32 i;

    if (n > 0x10) {
        a = (u32)dst & 3;
        if (a != 0) {
            do {
                a = (a + 1) & 3;
                *dst++ = 0;
                n--;
            } while (a != 0);
        }
        w = n >> 2;
        for (i = 0; i < w; i++) {
            *(u32 *)dst = 0;
            dst += 4;
        }
        n -= w * 4;
        if (n == 0) {
            return;
        }
        for (i = 0; i < n; i++) {
            *dst++ = 0;
        }
    } else {
        for (i = 0; i < n; i++) {
            *dst++ = 0;
        }
    }
}

int func_80074EE0(u8 *a, u8 *b, int n) {
    int i;

    for (i = 0; i < n; i++) {
        if (*a++ != *b++) {
            return -1;
        }
        if (*a == 0) {
            break;
        }
    }
    return 0;
}
