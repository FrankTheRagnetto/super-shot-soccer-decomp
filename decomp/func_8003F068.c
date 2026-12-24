/* pad_read_onball_command - Reads what the human player asks while he has the ball: a special shot (L1 + triangle/square/cross for his 3 special shots) or one of the three action buttons: shoot, pass, charged kick. */
typedef unsigned char u8; typedef unsigned short u16;
extern u16 D_800F77BC[]; extern u16 D_800F0FB0[]; extern u16 D_800F7D0C[]; extern u16 D_800F7910[]; extern u16 D_800F77C4[];
u8 special_shot_available(u8, int, int);

int pad_read_onball_command(u16 arg0, u16 arg1) {
    u8 ret = 0;
    u8 r;
    if (D_800F77BC[arg1] & 4) {
        if (D_800F0FB0[arg1] & 0x10) {
            r = special_shot_available(arg0, 0, 1);
            if (r != 0x6A) ret = r | 0x80;
        } else if (D_800F0FB0[arg1] & 0x80) {
            r = special_shot_available(arg0, 1, 1);
            if (r != 0x6A) ret = r | 0x80;
        } else if (D_800F0FB0[arg1] & 0x40) {
            r = special_shot_available(arg0, 2, 1);
            if (r != 0x6A) ret = r | 0x80;
        }
    } else {
        if (D_800F0FB0[arg1] & D_800F7D0C[arg1]) ret = 1;
        else if (D_800F0FB0[arg1] & D_800F7910[arg1]) ret = 2;
        else if (D_800F0FB0[arg1] & D_800F77C4[arg1]) ret = 3;
    }
    return ret;
}
