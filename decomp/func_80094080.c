/* script_play_wait - Starts a 2D screen animation on top of what is already showing and waits until it has finished, used by the skippable title intro. */
typedef unsigned char u8; typedef int s32;

typedef struct { u8 data[0x14]; } Slot;

extern s32 D_800E9628;
extern Slot D_800ECDD0[];
extern Slot D_800ECE48[];

void script_channel_start(s32, void *);
s32 script_frame_update(Slot *, s32);
void task_sleep(s32);

void script_play_wait(void *arg0, s32 arg1) {
    script_channel_start(0, arg0);
    while (arg1 == 0 ? script_frame_update(&D_800ECDD0[D_800E9628], 3)
                     : script_frame_update(&D_800ECE48[D_800E9628], 3)) {
        task_sleep(1);
    }
}
