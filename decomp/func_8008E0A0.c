/* sfx_key_off_unused - Leftover routine that would stop one of six numbered sounds; the game never uses it. */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Col4;

typedef struct {
    u16 a;
    u16 b;
    u16 c;
} Tri6;

extern Tri6 D_800DDB3C[];
void func_800C5244(s32, s32);

void func_8008E098(void) {
}

void func_8008E0A0(s32 arg0) {
    func_800C5244(D_800DDB3C[arg0].a, D_800DDB3C[arg0].b);
}
