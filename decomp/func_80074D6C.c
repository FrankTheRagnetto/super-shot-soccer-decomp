/* mem_copy - Copies a block of memory from one place to another, a word at a time when it can. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

void func_80074D6C(u8 *src, u8 *dst, u32 n) {
    u32 a;
    u32 b;

    a = (u32)src & 3;
    b = (u32)dst & 3;
    if ((a ^ b) == 0 && n > 0x10) {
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
