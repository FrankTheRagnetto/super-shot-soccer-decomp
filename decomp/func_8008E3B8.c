/* ambient_stop - Stops a background sound and frees its slot. */
typedef int s32; typedef short s16;
typedef struct { s16 a; s16 b; s32 c; s32 d; } E;
extern E D_8010C428[];
void SsUtKeyOff(s32);
void ambient_stop(s32 arg0) {
    if (D_8010C428[arg0].a < 0x18) {
        SsUtKeyOff(D_8010C428[arg0].a);
    }
    D_8010C428[arg0].a = 0xFF;
    D_8010C428[arg0].b = 0;
    D_8010C428[arg0].c = 0;
    D_8010C428[arg0].d = 0;
}
