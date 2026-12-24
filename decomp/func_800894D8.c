/* prematch_team_setup_screen - Shows the team setup screen before kick-off where each player can change his team's formation, style and line-up, and waits until both are done. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 a; s32 b; } S8;
typedef struct { s16 a; s16 b; } S4;

extern u8 D_80098BFE;
extern S8 D_800DF5DC;
extern S4 D_800DF5E4;
extern u8 D_800F77AE;
extern u8 D_800F77AF;
extern u8 D_800F7C5E;
extern u8 D_800F7C5F;
extern s8 D_800F955C;
extern s8 D_800F955D;

void script_start(u8 *, s32);
void task_sleep(s32);
void team_setup_menu_init(s32, s32);
s32 team_setup_menu_update(s32);
void script_stop(void);

void prematch_team_setup_screen(void) {
    script_start(&D_80098BFE, 0);
    task_sleep(1);
    D_800DF5DC.a = D_800F77AE;
    D_800DF5DC.b = D_800F77AF;
    D_800DF5E4.a = D_800F7C5E;
    D_800DF5E4.b = D_800F7C5F;
    team_setup_menu_init(D_800F955C, D_800F955D);
    while (team_setup_menu_update(0) >= 0 && team_setup_menu_update(1) >= 0) {
        task_sleep(1);
    }
    D_800F77AE = D_800DF5DC.a;
    D_800F77AF = D_800DF5DC.b;
    D_800F7C5E = D_800DF5E4.a;
    D_800F7C5F = D_800DF5E4.b;
    script_stop();
}
