/* options_label_difficulty - Shows on the Options screen the chosen difficulty: Very Easy, Easy, Normal, Hard or Very Hard. */
typedef unsigned short u16; typedef int s32;
extern char D_800A090A[], D_800A0926[], D_800A093A[], D_800A0952[], D_800A0966[];
void script_channel_start(s32, char *);
void options_label_difficulty(u16 arg0) {
    switch (arg0) {
    case 0: script_channel_start(2, D_800A090A); break;
    case 1: script_channel_start(2, D_800A0926); break;
    case 2: script_channel_start(2, D_800A093A); break;
    case 3: script_channel_start(2, D_800A0952); break;
    case 4: script_channel_start(2, D_800A0966); break;
    }
}
