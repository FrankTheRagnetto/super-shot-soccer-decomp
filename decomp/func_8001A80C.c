/* frame_draw_match - Draws one whole frame of the match: camera, pitch and stadium, sky, flags, players, ball, markers, score display and weather, with slightly different steps for live play, pause or replay, and scripted scenes. */
typedef signed char s8;   typedef unsigned char u8;
typedef int s32;          typedef unsigned int u32;
typedef struct { u8 b[0x14]; } GsOT;

extern s32 D_800E9628;
extern s8 D_800F77AA;
extern u8 D_800DB410[];
extern GsOT D_800F78E0[];
extern u8 D_800F7852;
extern u8 D_800F0E96;
extern u8 D_800FBE75;
extern s8 D_800FA488;

void players_on_screen_update();
void player_detail_levels_set();
void pitch_stadium_draw();
void sky_horizon_update();
void GsSortBoxFill();
void stadium_flags_draw();
void players_anim_update();
void players_pose_build();
void players_draw();
void ball_draw();
void player_markers_draw();
void objects_move_all();
void players_ball_distances_update();
void players_separate_overlapping();
void match_hud_draw();
void ball_auto_trap_chooser();
void players_pose_build_replay();
void rain_update_draw();
void sound_fades_update();

void frame_draw_match(void) {
    players_on_screen_update();
    player_detail_levels_set();
    pitch_stadium_draw(D_800E9628);
    sky_horizon_update();
    if (D_800F77AA == 1) {
        GsSortBoxFill(D_800DB410, &D_800F78E0[D_800E9628], 1);
    }
    stadium_flags_draw(D_800E9628);
    switch (D_800F7852) {
    case 0:
        players_anim_update();
        players_pose_build();
        players_draw(D_800E9628);
        ball_draw(D_800E9628);
        player_markers_draw();
        objects_move_all();
        players_ball_distances_update();
        players_separate_overlapping();
        match_hud_draw();
        if (D_800F0E96 < 4) {
            ball_auto_trap_chooser();
        }
        break;
    case 1:
        players_pose_build_replay();
        players_draw(D_800E9628);
        ball_draw(D_800E9628);
        if (D_800FBE75 == 0) {
            player_markers_draw();
        }
        break;
    case 2:
        players_anim_update();
        players_pose_build();
        players_draw(D_800E9628);
        if (D_800FA488 == 1) {
            ball_draw(D_800E9628);
        }
        objects_move_all();
        break;
    }
    rain_update_draw();
    sound_fades_update();
}
