/* div_or_zero - Divides one whole number by another, answering 0 instead of failing when dividing by zero. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces. The original also leaves the quotient in $v1. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

/* a / b, answering 0 instead of failing when b is 0. */
s32 div_or_zero(s32 a, s32 b)
{
    if (b == 0) {
        return 0;
    }
    return a / b;
}
