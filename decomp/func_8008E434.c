/* team_sfx_play - Plays one of the 12 team-specific sounds (from the home or away team's own sound bank) at the effects volume, optionally fading it in, mainly for special-shot effects. */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct SndEnt {
    u8 prog;
    u8 tone;
    u8 note;
    u8 voice;
} SndEnt;

typedef struct VoiceSlot {
    s16 voice;
    s16 time;
    s32 vol;
    s32 step;
} VoiceSlot;

extern s32 D_8010B2E8;
extern SndEnt D_800DDBE8[];
extern s16 D_8010C2F2;
extern s16 D_8010C2F4;
extern VoiceSlot D_8010C300[];
extern VoiceSlot D_8010C390[];

int func_800C5814();
void func_800C5784();

void func_8008E434(s32 idx, s32 flag, s32 vol2, s32 scale, s32 time)
{
    s32 vol;
    u8 prog;
    u8 tone;
    u8 note;
    s16 voice;

    vol = (D_8010B2E8 * scale << 8) >> 16;
    prog = D_800DDBE8[idx].prog;
    tone = D_800DDBE8[idx].tone;
    note = D_800DDBE8[idx].note;
    voice = D_800DDBE8[idx].voice;
    if (vol >= 0x80) {
        vol = 0x7F;
    }
    if (flag == 0) {
        if (time < 2) {
            if (voice == func_800C5814(voice, D_8010C2F2, 0, prog, tone, note, vol, vol)) {
                D_8010C300[idx].vol = vol << 12;
                D_8010C300[idx].time = 0;
                D_8010C300[idx].step = 0;
                D_8010C300[idx].voice = voice;
            }
        } else {
            if (voice == func_800C5814(voice, D_8010C2F2, 0, prog, tone, note, (s16)vol2, (s16)vol2)) {
                func_800C5784(voice, (s16)vol2, vol, (s16)time);
                D_8010C300[idx].vol = vol2 << 12;
                D_8010C300[idx].time = time;
                D_8010C300[idx].step = ((vol - vol2) << 12) / time;
                D_8010C300[idx].voice = voice;
            }
        }
    } else {
        voice += 5;
        if (time < 2) {
            if (voice == func_800C5814(voice, D_8010C2F4, 0, prog, tone, note, vol, vol)) {
                D_8010C390[idx].vol = vol << 12;
                D_8010C390[idx].time = 0;
                D_8010C390[idx].step = 0;
                D_8010C390[idx].voice = voice;
            }
        } else {
            if (voice == func_800C5814(voice, D_8010C2F4, 0, prog, tone, note, (s16)vol2, (s16)vol2)) {
                func_800C5784(voice, (s16)vol2, vol, (s16)time);
                D_8010C390[idx].vol = vol2 << 12;
                D_8010C390[idx].time = time;
                D_8010C390[idx].step = ((vol - vol2) << 12) / time;
                D_8010C390[idx].voice = voice;
            }
        }
    }
}
