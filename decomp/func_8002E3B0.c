/* player_behaviour_loop - A player's never-ending job: looks at what he has been told to do (run, wait, tackle, shoot...) and runs the matching behaviour. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
} Obj;

void func_8003BD78(); void func_8003943C(); void func_80036DFC(); void func_80080E08();
void func_800815F8(); void func_80038AEC(); void func_80038F78(); void func_8002ED04();
void func_80039620(); void func_80039D38(); void func_8003AA1C(); void func_8003A228();
void func_8007FCCC(); void func_80080684(); void func_8003813C(); void func_8003B9F4();
void func_80039128(); void func_800149AC();

void func_8002E3B0(Obj *obj, u8 idx) {
    for (;;) {
        obj->unk02 = obj->action;
        obj->flags &= 0xBFFF;
        switch (obj->unk02) {
        case 0:
            func_8003BD78(obj, idx);
            break;
        case 1:
            func_8003943C(obj, idx);
            break;
        case 2:
        case 3:
            func_80036DFC(obj, idx);
            break;
        case 4:
            func_80080E08(obj, idx);
            break;
        case 5:
            func_800815F8(obj, idx);
            break;
        case 6:
            func_80038AEC(obj, idx);
            break;
        case 7:
            func_80038F78(obj, idx);
            break;
        case 8:
            func_8002ED04(obj, idx);
            break;
        case 9:
            func_80039620(obj, idx);
            break;
        case 10:
            func_80039D38(obj, idx);
            break;
        case 11:
            func_8003AA1C(obj, idx);
            break;
        case 12:
        case 13:
            func_8003A228(obj, idx);
            break;
        case 14:
            func_8007FCCC(obj, idx);
            break;
        case 15:
            func_80080684(obj, idx);
            break;
        case 16:
        case 17:
            func_8003813C(obj, idx);
            break;
        case 18:
            func_8003B9F4(obj, idx);
            break;
        case 25:
            func_80039128(obj, idx);
            break;
        default:
            func_800149AC(1);
            break;
        }
    }
}
