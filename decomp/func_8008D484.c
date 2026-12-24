/* music_volume_set_level - Sets the music volume from the 16-step option (0-15) chosen on the Options screen. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
extern u8 D_800DDB1C[];
extern u32 D_80104FA0;
extern u8 D_80104FA4;
extern u8 D_80104788;
extern s32 D_800DDB2C[];
void cd_music_set_volume(u8, u32);
void exec_program(s32);
void music_volume_set_level(u32 arg0) {
    if (arg0 < 16) {
        D_80104FA4 = D_800DDB1C[arg0];
        cd_music_set_volume(D_80104FA4, D_80104FA0 = arg0);
    }
}
s32 cd_load_queue_busy(void) {
    if (D_80104788 != 0) {
        return -1;
    }
    return 0;
}
void exec_program_by_index(s32 arg0) {
    exec_program(D_800DDB2C[arg0]);
}
