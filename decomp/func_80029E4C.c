/* caption_sprite_draw - Draws the current match caption banner centred on the screen each frame, for 30 frames, then says it is over. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    u16 unkA;
    s32 rest[6];
} Obj24;

typedef struct {
    s32 w[5];
} Obj14;

typedef struct {
    Obj24 *ptr;
    u16 count;
    u16 idx;
} State;

extern State D_800FB628;
extern Obj24 D_800D1110[];
extern Obj14 D_800ECDD0[];
extern s32 D_800E9628;
void GsSortFastSprite(Obj24 *, Obj14 *, s32);

s32 caption_sprite_draw(void) {
    if (D_800FB628.count < 30) {
        D_800FB628.ptr = (Obj24 *)0x1F800000;
        *(Obj24 *)0x1F800000 = D_800D1110[D_800FB628.idx];
        D_800FB628.ptr->unk4 = -(D_800FB628.ptr->unk8 >> 1);
        D_800FB628.ptr->unk6 = -(D_800FB628.ptr->unkA >> 1);
        GsSortFastSprite(D_800FB628.ptr, &D_800ECDD0[D_800E9628], 3);
        return ++D_800FB628.count < 30;
    }
    return 0;
}
