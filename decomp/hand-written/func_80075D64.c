/* fixed_div - Divides two numbers with a fractional part, answering 0 instead of failing when either one is zero. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces. The original has no divide-by-zero trap: with |b| < 4096 the second division divides by 0 and the console gives a junk value. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

/* a / b for numbers where 4096 means 1.0; 0 when either is 0.
   Whole part first, then the remainder divided by b/4096 for the fraction. */
s32 fixed_div(s32 a, s32 b)
{
    if (b == 0 || a == 0) {
        return 0;
    }
    return ((a / b) << 12) + (a % b) / (b >> 12);
}
