typedef unsigned char u8; typedef int s32;
void func_8008DFF0(s32);
int func_800149AC();
int func_80096930();
void func_80024814(s32 arg0)
{
    s32 temp_s0;

    temp_s0 = arg0 & 0xFF;
    func_800149AC(1);
    func_8008DFF0(temp_s0);
    func_800149AC(0xF);
    func_80096930(4);
    func_800149AC(0xF);
}
