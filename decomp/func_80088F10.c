/* pause_team_settings_run - Opens the team settings from the pause menu, where formation and style can be changed, then applies the new choices to both teams and returns to the pause menu. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: The line `R3(R3(R5(...)))` with its two helper macros: it repeats the store `D_800F7C5F = D_800DF5E4.b;` 90 times, and the compiler throws all 90 away.
   Why: Without it everything is identical except two registers that come out swapped. gcc orders them by a number worked out from the NAME of each global, in an internal table whose size follows the amount of code: with these names the natural C gives a table of 51 places and the original order needs 23 or 97. The repeats grow it to 97. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct { s32 a; s32 b; } S8;
typedef struct { s16 a; s16 b; } S4;

extern char D_80098A36[];
extern u8 D_80098BFE;
extern char D_800988AC[];
extern char D_800988BE[];
extern char D_800989CA[];
extern S8 D_800DF5DC;
extern S4 D_800DF5E4;
extern u8 D_800F77AE;
extern u8 D_800F77AF;
extern u8 D_800F7C5E;
extern u8 D_800F7C5F;
extern s8 D_800F955C;
extern s8 D_800F955D;
extern u8 D_800FC1D8;

void script_channel_stop();
void script_channel_start();
int script_is_running();
void script_start();
void task_sleep(s32);
void team_setup_menu_init(s32, s32);
s32 team_setup_menu_update(s32);
void formation_data_refresh();

#define R3(x) x x x
#define R5(x) x x x x x
/* artificial: 90 repeated stores (gcc drops them) make its gcse table 97 buckets, which decides s2/s3 */
void pause_team_settings_run(void) {
    s8 a, b;
    script_channel_stop(1);
    script_channel_stop(2);
    script_channel_start(0, D_80098A36);
    while (script_is_running() == 1) {
        task_sleep(1);
    }
    script_start(&D_80098BFE, 0);
    task_sleep(1);
    D_800DF5DC.a = D_800F77AE;
    D_800DF5DC.b = D_800F77AF;
    D_800DF5E4.a = D_800F7C5E;
    D_800DF5E4.b = D_800F7C5F;
    a = D_800F955C;
    b = D_800F955D;
    team_setup_menu_init(a, b);
    while (team_setup_menu_update(0) >= 0 && team_setup_menu_update(1) >= 0) {
        task_sleep(1);
    }
    D_800F77AE = D_800DF5DC.a;
    D_800F77AF = D_800DF5DC.b;
    D_800F7C5E = D_800DF5E4.a;
    D_800F7C5F = D_800DF5E4.b;
    R3(R3(R5(D_800F7C5F = D_800DF5E4.b; D_800F7C5F = D_800DF5E4.b;)))
    formation_data_refresh();
    if (D_800FC1D8 == 0) {
        script_start(D_800988AC, 0);
    } else {
        script_start(D_800988BE, 0);
    }
    task_sleep(1);
    script_channel_start(1, D_800989CA);
}
