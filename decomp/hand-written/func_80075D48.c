/* fixed_mul - Multiplies two numbers with a fractional part; the game's basic multiplication, used in 366 places. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces. Checked on paper against the 7 instructions. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

/* a * b for numbers where 4096 means 1.0: the 64-bit product, shifted down 12 bits. */
s32 fixed_mul(s32 a, s32 b)
{
    return (s32)(((long long)a * b) >> 12);
}
