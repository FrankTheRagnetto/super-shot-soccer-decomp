/* sprite_show - Shows again a screen picture hidden by sprite_hide. */
typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 b0;
    u8 pad1[0x53];
    u16 h54;
    u8 pad56[0x6E];
    u8 bC4;
    u8 padC5[3];
} Rec;

extern Rec D_8010C7B8[];

void sprite_show(s32 i) {
    D_8010C7B8[i].b0 = D_8010C7B8[i].bC4;
}

u16 sprite_get_clut_x(s32 i) {
    return (D_8010C7B8 + i)->h54;
}
