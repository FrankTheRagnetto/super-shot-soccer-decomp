/* player_meet_incoming_ball - Behaviour 7: the player runs to where a moving ball will arrive, waits for it and controls it, giving up as soon as someone else gets it. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    u8  pad20[0x6C - 0x20];
    u8  unk6C;
    u8  pad6D[0xD1 - 0x6D];
    u8  kick;
    u8  padD2[0x100 - 0xD2];
} Obj;

extern Obj D_800F7D28[24];
extern u8 D_800F7C71;
extern u8 D_800F0F42;
extern s16 D_800F9560[24];

void func_8004871C();
int func_80038784();
unsigned int func_8004B600();
int func_800389EC();
void func_8004E264();
void func_800149AC();
int func_8002EA64();

void func_80038F78(Obj *obj, u8 idx)
{
    s32 pos[2];
    int st;
    u16 i;
    u8 n;
    u8 last;

    last = D_800F7C71;
top:
    if (D_800F7D28[23].kick != 0x6A) {
        func_8004871C(obj, idx);
    }
    st = func_80038784(obj, idx, 2);
    if (st == 0) {
        pos[0] = obj->x;
        pos[1] = obj->y;
    }
    n = D_800F7D28[23].unk6C + 5;
    for (i = 0; i < n; i++) {
        if (st == 0 && func_8004B600(obj, pos[0], pos[1]) >= 0xB65) {
            goto top;
        }
        if (func_800389EC(obj, idx) == 1) {
            break;
        }
        if (obj->action == 0x19) {
            break;
        }
        if (D_800F0F42 != 0x17 || last != D_800F7C71) {
            func_8004E264(obj, idx);
            break;
        }
        if (st == 1) {
            obj->heading = obj->spin = D_800F9560[idx];
        }
        func_800149AC(1);
    }
    while (func_8002EA64(obj) != 1) {
        func_800149AC(1);
    }
}
