/* special27_shockwave_hit_loop - The hitting part of the shockwave special (kind 27): for a second and a half, every outfield player of either team who is near the spot and not too high in the air is made to stumble. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x34];
} Rec;

typedef struct {
    u16 flags;
    u8 unk02;
    u8 pad03[0x15];
    s32 x;
    s32 y;
    s32 z;
    u8 pad24[0x73 - 0x24];
    u8 unk73;
    u8 pad74[0x88 - 0x74];
    Rec *unk88;
    u8 pad8C[0x100 - 0x8C];
} Obj;

extern Obj D_800F7D28[24];
void player_stumble_lose_ball();
void player_task_start();
void task_sleep();
void special_shot_finish();
void task_exit();

void special27_shockwave_hit_loop(Obj *arg0, u8 arg1)
{
    s32 x;
    s32 y;
    s32 j;
    s32 i;
    s32 dx;
    s32 dy;
    s32 h;
    Obj *base;
    Rec *r;
    Obj *o;

    x = arg0->x;
    y = arg0->y;
    for (j = 0; j < 90; j++) {
        for (i = 0; i < 22; i++) {
            if (arg1 == i) continue;
            if (i == 0) continue;
            if (i == 11) continue;
            base = D_800F7D28;
            o = (Obj *)((i << 8) + (s32)base);
            if (!(o->flags & 0x8000)) continue;
            if (o->flags & 0x2000) continue;
            dx = (x - D_800F7D28[i].x) >> 12;
            dy = (y - D_800F7D28[i].y) >> 12;
            if (dx * dx + dy * dy < 0x718E4) {
                r = D_800F7D28[i].unk88;
                r += o->unk73 >> 1;
                h = r->unk2 << 12;
                if (D_800F7D28[i].z - h < 0xCCCCC) {
                    o->unk02 = 0x17;
                    player_task_start(player_stumble_lose_ball, o, (u8)i);
                }
            }
        }
        task_sleep(1);
    }
    special_shot_finish(arg1);
    task_exit();
}
