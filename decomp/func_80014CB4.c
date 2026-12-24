/* match_load_task - Background job that loads everything a match needs from the disc (pitch, stadium, kits, goalkeepers, referee, heads, effects, animations, sounds) while the pre-match screens are showing. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: Inside the last loop, `u16 k; k = j;` and the line `if (i) q = 0;` (`q` is never read after it, so the test leaves no code).
   Why: Without them 176 of the 181 words come out identical: one instruction (an `andi`) lands a few lines away. It keeps its place only if gcc sees a branch there while it works, and the dead test gives it one that later disappears. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u8 pad00[0x6A];
    u8 unk6A;
    u8 pad6B[0x100 - 0x6B];
} Obj;
extern Obj D_800F7D28[];
extern u8 D_800E965C;
extern u8 D_800EC570;
extern s8 D_800F7C18;
extern u8 D_800F9552;
extern u32 D_800F9AA0;
extern u8 D_800F9AA8[];
extern u16 D_800E971C;
extern u16 D_800E971E;
extern u8 D_800F7C54;
extern u8 D_800F7C55;
extern u8 D_800F7C5B;
extern u8 D_800F7C5D;
typedef struct { u8 pad[0xD8]; u8 unkD8[0x180 - 0xD8]; } S97E0;
extern S97E0 D_800E97E0[];
extern s8 D_800F7851;
extern s8 D_801034E9;
extern s32 D_800E9654;
void load_pitch(s32);
void load_stadium_variant(s32);
void head_model_load(s32, s32);
void load_keeper_kit(s32, s32);
void load_referee(void);
void load_team_kit_players(u16, u16, u16);
void model_load_slot(u16, s32);
void model_load_copies(u16, s32, s32, s32);
void load_anim_bank(void);
void load_team_textures(void);
void effect_model_193_load(void);
void match_scene_setup(void);
void shadow_setup_default(void);
void formation_buffers_alloc(void);
void replay_buffer_alloc(void);
void team_special_fx_load();
void tim_load(s32);
void team_sound_banks_load(void);
void fade_in_black(s32);
void fade_out_black(s32);
void model_kit_texture_set();
void task_sleep();
int task_exit();

void match_load_task(void) {
    s32 i;
    Obj *p;
    s32 t;
    s32 j;
    S97E0 *q;
    u8 *d;

    D_800EC570 = 0;
    if (D_800F7C18 == 0) {
        fade_in_black(8);
    }
    tim_load(0x119);
    tim_load(0x1B5);
    tim_load(0x1B6);
    tim_load(0x1B7);
    D_800EC570++;
    load_team_textures();
    D_800EC570++;
    load_pitch(D_800E965C);
    D_800EC570++;
    load_stadium_variant(D_800F9552);
    D_800EC570++;
    model_load_slot(0xA, 2);
    match_scene_setup();
    D_800EC570 = 7;
    team_sound_banks_load();
    model_load_slot(9, 4);
    load_keeper_kit(D_800F7C54, 1);
    load_keeper_kit(D_800F7C55, 2);
    load_team_kit_players(D_800E971C, D_800F7C5B, 1);
    load_team_kit_players(D_800E971E, D_800F7C5D, 2);
    load_referee();
    q = D_800E97E0;
    for (i = 18; i < 29; i++) {
        model_kit_texture_set(q[i].unkD8, 0x19, 7);
    }
    if (D_800F7851 == 0) {
        model_load_copies(0xF1, 0x83, 0x17, 0xF);
    } else {
        model_load_copies(0xF2, 0x83, 0x17, 0xF);
    }
    effect_model_193_load();
    tim_load(8);
    team_special_fx_load(D_800E971C, 0);
    team_special_fx_load(D_800E971E, 1);
    load_anim_bank();
    head_model_load(8, 0x28);
    while (D_801034E9 == 1) {
        task_sleep(1);
    }
    t = D_800E9654;
    D_800F9AA0 = t;
    j = 0x12;
    i = 0;
    d = D_800F9AA8;
    p = D_800F7D28;
    for (; i < 22; j++, i++, p++) {
        {
u16 k;
k = j;
if (i) q = 0;
D_800E9654 = t;
t += 0x1194;
*(u8 *)(i + (u32)d) = p->unk6A;
head_model_load(p->unk6A, k);
}
        if (i == 15) {
            fade_out_black(15);
        }
    }
    D_800E9654 = t;
    replay_buffer_alloc();
    formation_buffers_alloc();
    shadow_setup_default();
    D_800EC570 = 9;
    task_exit();
}
