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
void SsVoKeyOff(s32, s32);

void sfx_empty_stub(void) {
}

void sfx_key_off_unused(s32 arg0) {
    SsVoKeyOff(D_800DDB3C[arg0].a, D_800DDB3C[arg0].b);
}
