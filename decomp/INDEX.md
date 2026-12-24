# What each piece is

1135 of the 1491 pieces have a working name and one line on what they do, read from the code and from how the game calls them. The same line is the first line of each file. Files keep the name `func_<address>`: the address is what the checks use.

## graphics (226)

| piece | name | what it does |
|---|---|---|
| [80013228](func_80013228.c) | `frame_clear_bg` | Each frame tells the drawing system to wipe the screen with the background colour; during a match the colour is the sky or the ground colour depending on where the horizon falls. |
| [80013300](func_80013300.c) | `set_clear_color` | Sets the background colour the screen is wiped with each frame. |
| [80013664](func_80013664.c) | `clear_screen_vram` | Wipes the visible screen area of video memory to the background colour. |
| [80015248](func_80015248.c) | `world_coord_init` | Resets the world's base position and rotation that all 3D models of the match hang from. |
| [80015298](func_80015298.c) | `tim_load_side` | Loads a team picture into video memory either in the home team's place or shifted to the away team's place, so both kits fit at once. |
| [800152F8](func_800152F8.c) | `model_link_slot` | Hooks a loaded 3D model into one of the game's scene slots and attaches it to the world position. |
| [80015354](func_80015354.c) | `model_load_slot` | Loads a 3D model from the archive and puts it in an object slot. |
| [80015388](func_80015388.c) | `model_load_copies` | Loads a 3D model once and puts N copies of it in object slots spaced evenly. |
| [800155DC](func_800155DC.c) | `effect_model_193_load` | Loads the 18-piece 3D model (archive file 0x193) used by the after-goal/restart scene and by some special-shot effects, and prepares it hidden. (name and description are a best reading, not yet confirmed) |
| [80015608](func_80015608.c) | `tim_load_at` | Loads a picture file from the disc into video memory shifted by the given offsets. |
| [8001A6C8](func_8001A6C8.c) | `stadium_draw_on` | Switches the stadium back on after a special-shot blackout: the pitch, stands and flags are drawn again and the sky colour returns. |
| [8001A6E4](func_8001A6E4.c) | `stadium_draw_off` | Blacks out the stadium during a special-shot flash: stops drawing the pitch, stands and flags and makes the background black. |
| [8001A9E4](func_8001A9E4.c) | `frame_draw_stadium_only` | Each frame draws only the stadium surroundings (stadium, sky, flags, weather) without players or ball, for the moments outside live play. (name and description are a best reading, not yet confirmed) |
| [8001AC88](func_8001AC88.c) | `player_detail_levels_set` | Each frame chooses which players are drawn in full 3D: those on screen, the ball carrier and the two controlled players; the others only get their screen position worked out. |
| [8001AD58](func_8001AD58.c) | `clamp_screen_point` | Copies a screen point and keeps it inside the visible area, so the arrows over players stay on screen even when the player is off camera. |
| [8001B34C](func_8001B34C.c) | `star_markers_draw_unused` | Unused leftover: would draw a marker over each human team's special-shot star player, raised when the star is the player being controlled. (name and description are a best reading, not yet confirmed) |
| [8001B98C](func_8001B98C.c) | `marker_sprite_draw` | Draws one team's player marker picture at a point on screen (taller version when asked). |
| [8001BBC8](func_8001BBC8.c) | `stadium_flags_visibility_reset` | Decides which of the ten waving flags around the stadium are shown: all of them normally, the first three hidden for camera modes 3-5. (name and description are a best reading, not yet confirmed) |
| [8001BFD0](func_8001BFD0.c) | `model_draw_all_parts_unused` | Would draw every polygon group of a whole 3D model with the game's fast hand-written 3D routine; left-over code the shipped game never calls. |
| [8001C398](func_8001C398.c) | `model_vertex_table_get` | Gives where the list of corner points (vertices) of a loaded 3D model starts, so the game can bend the goal net and wave the flags. |
| [8001EC38](func_8001EC38.c) | `model_draw_prims` | Draws a whole 3D model (the ball, its shadow and some player parts) by sending each polygon group to the drawing routine for its kind. |
| [8001ED24](func_8001ED24.c) | `players_draw` | Each frame draws every player (and object 22) in full 3D, or, for those not worth drawing, only works out where they are on screen. |
| [8001FCAC](func_8001FCAC.c) | `body_part_draw` | Draws the polygons of one body part of a player with the game's fast hand-written 3D routine, picking one of two variants per polygon group. (name and description are a best reading, not yet confirmed) |
| [80020020](func_80020020.c) | `shadow_matrix_update` | Recomputes the light direction matrix used to cast the ball's shadow, from the current light angle and length. (name and description are a best reading, not yet confirmed) |
| [800200FC](func_800200FC.c) | `shadow_setup_default` | Sets the normal straight-down light for shadows and links each player to the shadow part of his model, unless the slanted-light stadium setting is on. (name and description are a best reading, not yet confirmed) |
| [80020504](func_80020504.c) | `shirt_number_poly_find` | Finds, inside the player body model, where the two polygons that carry the shirt number are. (name and description are a best reading, not yet confirmed) |
| [8002AA4C](func_8002AA4C.c) | `pitch_stadium_draw` | Each frame sets the camera view and draws the 3D pitch, its lines and the stadium models into the current screen buffer. (name and description are a best reading, not yet confirmed) |
| [8002AFB4](func_8002AFB4.c) | `rain_init` | Before a rainy match it sets up the falling rain: 80 streaks, a new one every 4 frames, falling fast, with random starting places. |
| [8002B410](func_8002B410.c) | `rain_streak_spawn` | Starts one rain streak at a random place across the screen at the top, with its falling speed and slant, so the rain keeps coming. |
| [8002B570](func_8002B570.c) | `sky_horizon_update` | Each frame works out where the horizon is on screen for the camera angle, so the sky colour fills above it and the grass-green box fills below it. |
| [8002B6C4](func_8002B6C4.c) | `sky_ground_colors_init` | Before the match sets the sky colour for the chosen weather/time (blue day, grey cloudy or rainy, dark night) and the green ground colour. |
| [80046918](func_80046918.c) | `special_palette_backup` | Saves the two normal colour palettes that special-shot scenes swap, so they can be put back afterwards. (name and description are a best reading, not yet confirmed) |
| [80046964](func_80046964.c) | `special_palette_swap_on` | Switches two colour palettes to their special-shot version (copied from the row just below each), once, for the special-shot scenes. (name and description are a best reading, not yet confirmed) |
| [800469C8](func_800469C8.c) | `special_palette_restore` | Puts back the two normal colour palettes saved at the start of the match, ending the special-shot colours. |
| [8005147C](func_8005147C.c) | `special_fx_end` | Ends a team's special-shot effect: stops its 12 effect sounds and clears the team's effect value. |
| [800516C8](func_800516C8.c) | `special_fx_00_setup` | Prepares the pieces of the on-screen effect of special-shot kind 0 (8 parts (spinning ball flash, 8005D090, spinning 3D piece on the ball, flat sprite, camera-facing sprite, 8005EBB4, 8006EBEC, 80070E9C) and 20 scratchpad pointers) for one team, before special_fx_00_play runs it; kind 0 belongs to teams 12, 20 (record 8) and 34 (shots 0x00-0x02). |
| [800518DC](func_800518DC.c) | `special_fx_00_play` | Plays the on-screen effect of special-shot kind 0 (probably the plain special power shot) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 0 belongs to teams 12, 20 (record 8) and 34 (shots 0x00-0x02). |
| [80051C50](func_80051C50.c) | `special_fx_01_setup` | Prepares the five pieces of the on-screen effect of special-shot kind 1 (shots 0x03-0x05, owned by teams 4, 21 and 27) for one team. |
| [80051D30](func_80051D30.c) | `special_fx_01_play` | Plays the on-screen effect of special-shot kind 1 (the special lob) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 1 belongs to teams 4 (record 10), 21 and 27 (shots 0x03-0x05). |
| [80051FF0](func_80051FF0.c) | `special_fx_02_setup` | Prepares the pieces of the on-screen effect of special-shot kind 2 (a spinning ball flash, the ball trail, 8005A508 and two 3D pieces from a table turned to the shooter (shotfx_piece_init_tbl)) for one team, before special_fx_02_play runs it; kind 2 belongs to teams 11 and 19 (shots 0x06-0x07). |
| [8005215C](func_8005215C.c) | `special_fx_02_play` | Plays the on-screen effect of special-shot kind 2 (a special shot aimed off to one side) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 2 belongs to teams 11 and 19 (shots 0x06-0x07). |
| [80052418](func_80052418.c) | `special_fx_03_setup` | Prepares the pieces of the on-screen effect of special-shot kind 3 (a spinning ball flash, 8005A508, a spark cloud on the ball and the ball trail) for one team, before special_fx_03_play runs it; kind 3 belongs to teams 4 (slot 2), 6 (slot 1) and 24 (shots 0x09-0x0B). |
| [800524E4](func_800524E4.c) | `special_fx_03_play` | Plays the on-screen effect of special-shot kind 3 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 3 belongs to teams 4 (slot 2), 6 (slot 1) and 24 (shots 0x09-0x0B). |
| [8005274C](func_8005274C.c) | `special_fx_04_setup` | Prepares the pieces of the on-screen effect of special-shot kind 4 (a spinning ball flash, 8005A508 and two 8005E224 pieces each with its own reset matrix (fx_matrix_reset_28)) for one team, before special_fx_04_play runs it; kind 4 belongs to teams 16, 18 and 23 (shots 0x0C-0x0E). |
| [80052A6C](func_80052A6C.c) | `special_fx_04_play` | Plays the on-screen effect of special-shot kind 4 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 4 belongs to teams 16, 18 and 23 (shots 0x0C-0x0E). |
| [80052D08](func_80052D08.c) | `special_fx_05_setup` | Prepares the pieces of the on-screen effect of special-shot kind 5 (shots 0x0F-0x11, owned by teams 3, 7 and 13, both with and without the ball) for one team. |
| [80052DE8](func_80052DE8.c) | `special_fx_05_play` | Plays the on-screen effect of special-shot kind 5 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 5 belongs to teams 3, 7 and 13, in slot 0 and slot 3 (shots 0x0F-0x11). |
| [80052FD0](func_80052FD0.c) | `special_fx_06_setup` | Prepares the pieces of the on-screen effect of special-shot kind 6 (shots 0x12-0x14, owned by teams 1, 2 and 5; probably the heavy bouncing shot) for one team. |
| [800530A8](func_800530A8.c) | `special_fx_06_play` | Plays the on-screen effect of special-shot kind 6 (the bouncing shot) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 6 belongs to teams 1, 2 (record 8) and 5 (shots 0x12-0x14). |
| [8005331C](func_8005331C.c) | `special_fx_07_setup` | Prepares the pieces of the on-screen effect of special-shot kind 7 (a full-screen colour wash, 8005D090, two glowing pictures on the ball, a sparkle on the ball, a black-out, 8005EBB4 and 80070E9C) for one team, before special_fx_07_play runs it; kind 7 belongs to team 8 (record 5) and team 33 (record 1), both in slot 6 (shots 0x15-0x16). |
| [80053488](func_80053488.c) | `special_fx_07_play` | Plays the on-screen effect of special-shot kind 7 (the freeze shot: very fast flat drive) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 7 belongs to team 8 (record 5) and team 33 (record 1), both in slot 6 (shots 0x15-0x16). |
| [800537BC](func_800537BC.c) | `special_fx_08_setup` | Prepares the pieces of the on-screen effect of special-shot kind 8 (the ball trail, a colour, a spinning ball flash, 8005A508, a spark cloud and three more 3D pieces (8006DF1C, 8006E4EC, 8006F66C)) for one team, before special_fx_08_play runs it; kind 8 belongs to teams 14, 15 and 22 (record 8) (shots 0x18-0x1A). |
| [80053A88](func_80053A88.c) | `special_fx_08_play` | Plays the on-screen effect of special-shot kind 8 (the special pass, effect drawn on the receiver) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 8 belongs to teams 14, 15 and 22 (record 8) (shots 0x18-0x1A). |
| [80053DFC](func_80053DFC.c) | `special_fx_09_setup` | Prepares the pieces of the on-screen effect of special-shot kind 9 (piece 8005BBFC and a 3D piece fx_piece_reset_0x34) for one team, before special_fx_09_play runs it; kind 9 belongs to teams 9, 31 and 33, slot 1 (shots 0x1B-0x1D). |
| [80053EAC](func_80053EAC.c) | `special_fx_09_play` | Plays the on-screen effect of special-shot kind 9 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 9 belongs to teams 9, 31 and 33, slot 1 (shots 0x1B-0x1D). |
| [80054094](func_80054094.c) | `special_fx_10_setup` | Prepares the pieces of the on-screen effect of special-shot kind 10 (shots 0x1E-0x20, owned by teams 4, 20 and 29) for one team. |
| [8005419C](func_8005419C.c) | `special_fx_10_play` | Plays the on-screen effect of special-shot kind 10 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 10 belongs to teams 4, 20 and 29, slot 1 (shots 0x1E-0x20). |
| [800543D0](func_800543D0.c) | `special_fx_11_setup` | Prepares the pieces of the on-screen effect of special-shot kind 11 (shots 0x21-0x23, owned by team 0 record 9 and team 21 record 8) for one team. |
| [800544AC](func_800544AC.c) | `special_fx_11_play` | Plays the on-screen effect of special-shot kind 11 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 11 belongs to team 0 (record 9) and team 21 (record 8) (shots 0x21-0x22). |
| [800546E0](func_800546E0.c) | `special_fx_12_setup` | Prepares the pieces of the on-screen effect of special-shot kind 12 (shots 0x24-0x26, owned by teams 13 and 32) for one team. |
| [80054838](func_80054838.c) | `special_fx_12_play` | Plays the on-screen effect of special-shot kind 12 (the steering run) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 12 belongs to teams 13 and 32 (shots 0x24-0x25). |
| [80054A70](func_80054A70.c) | `special_fx_13_setup` | Prepares the pieces of the on-screen effect of special-shot kind 13 (shots 0x27-0x29, owned by teams 18, 19 and 26) for one team. |
| [80054B44](func_80054B44.c) | `special_fx_13_play` | Plays the on-screen effect of special-shot kind 13 (the aura that knocks down opponents in front) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 13 belongs to teams 18 (record 6), 19 and 26, slot 1 (shots 0x27-0x29). |
| [80054D2C](func_80054D2C.c) | `special_fx_14_setup` | Prepares the pieces of the on-screen effect of special-shot kind 14 (shots 0x2A-0x2C, owned by teams 10, 27 and 34) for one team. |
| [80054E70](func_80054E70.c) | `special_fx_14_play` | Plays the on-screen effect of special-shot kind 14 (a special during which the ball is hidden) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 14 belongs to teams 10, 27 (record 9) and 34, slot 1 (shots 0x2A-0x2C). |
| [800550A4](func_800550A4.c) | `special_fx_15_setup` | Prepares the pieces of the on-screen effect of special-shot kind 15 (shots 0x2D-0x2F, owned by teams 17 and 30) for one team. |
| [80055198](func_80055198.c) | `special_fx_15_play` | Plays the on-screen effect of special-shot kind 15 (the charge that knocks over everyone close) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 15 belongs to teams 17 and 30 (shots 0x2D-0x2E). |
| [800553CC](func_800553CC.c) | `special_fx_16_setup` | Prepares the pieces of the on-screen effect of special-shot kind 16 (a 3D piece fx_piece_reset_0x34 and piece 8005BBFC) for one team, before special_fx_16_play runs it; kind 16 belongs to teams 22 and 28, slot 1 (shots 0x30-0x31). |
| [8005547C](func_8005547C.c) | `special_fx_16_play` | Plays the on-screen effect of special-shot kind 16 (the spin dribble, ball hidden) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 16 belongs to teams 22 and 28, slot 1 (shots 0x30-0x31). |
| [80055664](func_80055664.c) | `special_fx_17_setup` | Prepares the pieces of the on-screen effect of special-shot kind 17 (shots 0x33-0x35, owned by team 2 and team 15 record 7) for one team. |
| [800557BC](func_800557BC.c) | `special_fx_17_run` | Plays the on-screen effect of special-move kind 17 (Uruguay's and Portugal's second move, probably "La Plata Dribble" / "Ocean Wave") for the team that used it, frame by frame with its sounds, until every piece has finished. |
| [80055A2C](func_80055A2C.c) | `special_fx_18_setup` | Prepares the five on-screen pieces of the effect of special shot kind 18 (the curling shot of Brazil, Japan and Yugoslavia, probably "Canary Shot" / "Samurai Blade" / "Danube Stream") for one team. |
| [80055C0C](func_80055C0C.c) | `special_fx_18_run` | Plays the on-screen effect of special shot kind 18 (the curling shot of Brazil, Japan and Yugoslavia) for the team that used it, frame by frame with its sounds, until every piece has finished. |
| [80055EB8](func_80055EB8.c) | `special_fx_19_setup` | Prepares the effect of special-shot kind 19, the special pass (shots 0x39-0x3B, owned by teams 0, 26 and 29), and clears that team's 'special pass just kicked' trigger. |
| [80055F7C](func_80055F7C.c) | `special_fx_19_run` | Plays the effect of special-move kind 19, the special pass (France, Croatia, Belgium; probably "Tricolor Beam" / "Adriatic Flash" / "Blue Bird"): a glowing ribbon on the ball and, each time the pass is kicked, a rising shape on the kicker with the team sound. |
| [800561E8](func_800561E8.c) | `special_fx_20_setup` | Gets ready the on-screen pieces of the effect for special-shot kind 20 (a rising 3D shape, a trail behind the ball and a third 3D piece) for one team. |
| [800562D0](func_800562D0.c) | `special_fx_20_run` | Plays the on-screen effect of special-move kind 20 (a set-piece move of Korea and Ecuador, probably "Seoul Tower" / "Andes Throw"): a rising 3D shape, a glowing trail behind the ball and a third 3D piece. |
| [80056500](func_80056500.c) | `special_fx_21_setup` | Gets ready the on-screen pieces of the effect for special-shot kind 21 (a rising 3D shape plus one more piece) for one team. |
| [800565F4](func_800565F4.c) | `special_fx_21_run` | Plays the on-screen effect of special-move kind 21 (a no-ball move of Korea, Portugal and Mexico, probably "Tiger Charge" / "Shark Splash" / "Sidewinder"): a 3D piece plus a rising 3D shape. |
| [800567E0](func_800567E0.c) | `special_fx_22_setup` | Prepares the three on-screen pieces of the effect of special-move kind 22, the "Charge" tackle of Uruguay, Costa Rica and Argentina, for one team. |
| [80056944](func_80056944.c) | `special_fx_22_run` | Plays the effect of special-move kind 22, the "Charge" tackle of Uruguay, Costa Rica and Argentina: a 3D piece, glowing five-sided rings around the player and a rising 3D shape. |
| [80056B80](func_80056B80.c) | `special_fx_23_setup` | Gets ready the on-screen pieces of the effect for special-shot kind 23 (a rising 3D shape plus a turning 3D piece) for one team. |
| [80056C3C](func_80056C3C.c) | `special_fx_23_run` | Plays the on-screen effect of special-move kind 23 (a no-ball move of Turkey and USA, probably "Trojan Horse" / "Freedom Goddess"): a rising 3D shape plus a turning 3D piece. |
| [80056E24](func_80056E24.c) | `special_fx_24_setup` | Gets ready the on-screen pieces of the effect for special-shot kind 24 (a 3D shape at the shot's target spot, a cloud of up to 30 particles and a rising 3D shape) for one team. |
| [80056F10](func_80056F10.c) | `special_fx_24_run` | Plays the on-screen effect of special-move kind 24 (the "wall" defence of Denmark, South Africa and China, probably "Viking Ship" / "Golden Wall" / "Great Wall"): a 3D shape at the aimed spot, a cloud of particles and a rising 3D shape. |
| [8005713C](func_8005713C.c) | `special_fx_25_setup` | Prepares the two on-screen pieces of the effect of special-move kind 25 (the defensive wall of Slovenia, Italy and Russia, probably "Alpine Wall" / "Catenaccio" / "Aurora Wall") for one team: a 3D shape at the aimed spot and a rising 3D shape. |
| [800571E4](func_800571E4.c) | `special_fx_25_run` | Plays the on-screen effect of special-move kind 25 (the defensive wall of Slovenia, Italy and Russia): a 3D shape with an animated picture at the aimed spot and a rising 3D shape. |
| [800573C8](func_800573C8.c) | `special_fx_26_setup` | Prepares the two on-screen pieces of the effect of special-move kind 26 (a no-ball move of Saudi Arabia, Sweden and Japan, probably "Desert Storm" / "Blizzard" / "Kamikaze") for one team. |
| [80057454](func_80057454.c) | `special_fx_26_run` | Plays the on-screen effect of special-move kind 26 (Saudi Arabia, Sweden, Japan): one large effect piece plus a rising 3D shape. |
| [80057640](func_80057640.c) | `special_fx_27_setup` | Prepares the six on-screen pieces of the effect of special-move kind 27, the "Tower" move of France, Nigeria and England ("Eiffel Tower", "Oil Tower", "Big Ben"), for one team. |
| [80057910](func_80057910.c) | `special_fx_27_run` | Plays the effect of special-move kind 27, the "Tower" move of France, Nigeria and England: six 3D pieces built on the player's spot, ending with a rising shape. |
| [80057C00](func_80057C00.c) | `special_fx_28_setup` | Prepares the five on-screen pieces of the effect of special-move kind 28 (a no-ball move of Senegal, Ireland and Ecuador, probably "Desert Rally" / "Celtic Magic" / "Condor Wing") for one team. |
| [80057E0C](func_80057E0C.c) | `special_fx_28_run` | Plays the effect of special-move kind 28 (Senegal, Ireland, Ecuador): a row of 30 small pieces, a rising shape, a 3D piece, sparkles around the ball and one more piece. |
| [800580C4](func_800580C4.c) | `special_fx_29_setup` | Gets ready the on-screen pieces of the effect for special-shot kind 29 (a spinning flash on the ball, sprites and two more 3D pieces) for one team. |
| [800581E0](func_800581E0.c) | `special_fx_29_run` | Plays the effect of goalkeeper special kind 29 (Paraguay's and the Netherlands' keeper move, probably "Charisma Punch" / "Orange Smash"): a spinning flash on the ball, sprites and two more 3D pieces. |
| [80058438](func_80058438.c) | `special_fx_30_setup` | Prepares the two on-screen pieces of the effect of goalkeeper special kind 30 (Poland's and Italy's keeper move, "Baltic Wave" / "Azzuri Wave") for one team. |
| [800584F4](func_800584F4.c) | `special_fx_30_run` | Plays the effect of goalkeeper special kind 30 (Poland, Italy, the "Wave" save): a rising 3D shape and a turning 3D piece. |
| [800586DC](func_800586DC.c) | `special_fx_31_setup` | Gets ready the on-screen pieces of the goalkeeper's special kind 31 (a rising 3D shape, a burst in front of the goal and one more piece) and clears the team's 'keeper caught it' signal. |
| [80058858](func_80058858.c) | `special_fx_31_run` | Plays the on-screen effect of the goalkeeper special kind 31 (Germany's and Saudi Arabia's keeper move, probably 'Berlin Wall' / 'Efreeti Save'): a rising 3D shape, and when the keeper catches the ball a burst in front of the goal with glowing rings and the team sound. |
| [80058B5C](func_80058B5C.c) | `special_fx_32_setup` | Prepares the three on-screen pieces of the effect of special-move kind 32 (the team-spirit move of Paraguay, Germany and Tunisia, probably "Gods Voice" / "German Spirit" / "African Soul") for one team. |
| [80058BE4](func_80058BE4.c) | `special_fx_32_run` | Plays the effect of special-move kind 32 (Paraguay, Germany, Tunisia): two flat pictures and one more piece. |
| [80058E14](func_80058E14.c) | `special_fx_33_setup` | Prepares the pieces of the common follow-up effect (routine 33) played at the ball when most special shots finish: one 3D piece, a marker at the ball's spot and three bursts of flying bits. |
| [80059064](func_80059064.c) | `special_fx_33_run` | Plays the common follow-up effect at the ball after a special shot ends (bursts of flying bits around where the ball is), with its sounds. |
| [80059980](func_80059980.c) | `fx_ribbon_edge_points` | Works out the two edge points of a ribbon at one bend (from three points in a row and a width), so a special-shot trail can be drawn as a smooth band behind the ball. |
| [80059B54](func_80059B54.c) | `quad_around_segment` | Builds the four corners of a band of given width that follows a line between two points (used for streaks and beams). |
| [80059CEC](func_80059CEC.c) | `quad_across_segment_end` | Builds the four corners of a band across the end of a line, between two distances from it. |
| [80059E9C](func_80059E9C.c) | `fx_sprite_from_def` | Copies a sprite description for an effect and moves its picture coordinates into the home or away team's effect area of video memory. |
| [80059F34](func_80059F34.c) | `model_uv_shift_away` | Shifts the texture coordinates of a loaded 3D effect model so it uses the away team's copy of its pictures. (name and description are a best reading, not yet confirmed) |
| [8005A23C](func_8005A23C.c) | `screen_line_visible` | Tells whether at least one of the two ends of a line is on the screen. |
| [8005A2BC](func_8005A2BC.c) | `screen_tri_visible` | Tells whether at least one corner of a triangle is on the screen, so it is worth drawing. |
| [8005A374](func_8005A374.c) | `screen_quad_visible` | Tells whether at least one corner of a four-sided shape is on the screen, so it is worth drawing. |
| [8005ABBC](func_8005ABBC.c) | `shotfx_ball_flash_init` | Prepares the spinning flash sprite of a special-shot effect (drawn on the ball or a fixed spot, fading in and out): sets its start frame and resets its brightness. |
| [8005B084](func_8005B084.c) | `shotfx_ball_sparkle_init` | Prepares the random sparkles that flicker on the ball during a special-shot effect: sets the start frame and clears the last picked sparkle. |
| [8005B324](func_8005B324.c) | `fx_sprite3d_init` | Sets up an effect sprite that starts from the camera's point of view, picking its picture for the home or away team. (name and description are a best reading, not yet confirmed) |
| [8005B810](func_8005B810.c) | `shotfx_ball_trail_init` | Prepares the glowing trail that follows the ball during a special shot: sets the start frame and empties the trail. |
| [8005BBFC](func_8005BBFC.c) | `shotfx_ground_ring_init` | Prepares the flat ring of pictures that spreads out on the pitch around a player during many special-shot effects: builds its 16 picture pieces (twice, for the two screen buffers) in the home or away team's colours. |
| [8005C488](func_8005C488.c) | `bounce_shot_burst_init` | Prepares the three bursts of the bouncing special shot (kind 6, teams 1, 2, 5) that appear where the heavy ball hits the ground: places them at the ball and builds their picture pieces in the team's colours. |
| [8005D080](func_8005D080.c) | `bounce_shot_fx_active` | Tells the bouncing special shot's (kind 6) effect whether bounces are still coming. |
| [8005D090](func_8005D090.c) | `shotfx_ball_ribbon_init` | Prepares the coloured ribbon that streams behind the ball during some special shots (kinds 0, 7, 18, 19): builds its strip of picture pieces, one slice of the picture each, in the team's colours. |
| [8005D870](func_8005D870.c) | `shotfx_ball_model_init` | Prepares a spinning 3D piece shown on the ball during a special-shot effect by setting its start frame. |
| [8005DB88](func_8005DB88.c) | `fx_sprite_init` | Sets up a flat effect sprite, picking its picture for the home or away team. (name and description are a best reading, not yet confirmed) |
| [8005E08C](func_8005E08C.c) | `shotfx_spin_pair_draw_unused` | Would draw two spinning 3D pieces around a player; leftover test code the shipped game never calls. |
| [8005E224](func_8005E224.c) | `shotfx_sprite_trail_init` | Gets ready a piece of the kind-4 special effect (Germany, Ireland, Sweden): three flat sparkle pictures that will follow the ball as a trail, starting where the ball is now. (name and description are a best reading, not yet confirmed) |
| [8005EBB4](func_8005EBB4.c) | `shotfx_ball_light_rays_init` | Prepares the burst of 14 light rays that shoot out from the ball on screen during the special shots of kinds 0, 1, 7 and 29: builds their triangle pieces and gives each ray its angle and start time. |
| [8005F33C](func_8005F33C.c) | `shotfx_fullscreen_flash_init` | Prepares the full-screen picture flash of the team-spirit special move (kind 32: Paraguay, Germany, Tunisia) that appears bright and fades away in about a quarter of a second. |
| [8005F66C](func_8005F66C.c) | `fx_matrix_reset` | Puts an effect part's rotation back to straight (no turn) and remembers its number. |
| [8005FBCC](func_8005FBCC.c) | `shotfx_rising_model_init` | Prepares a 3D shape that grows upward from the ball, the shooter or his goalkeeper during a special-shot effect, by setting its start frame. |
| [8005FBD4](func_8005FBD4.c) | `shotfx_rising_model_draw` | Draws, each frame, the 3D shape of a special-shot effect that shoots upward (getting taller and thinner) from the ball, the player or his goalkeeper, and says when it has finished. |
| [8005FEF4](func_8005FEF4.c) | `shotfx_debris_burst_init` | Prepares a burst of 15 small flying bits that spring out from the ball, the shooter or his goalkeeper at the end of most special shots, each with its own random direction, speed and delay. |
| [80060504](func_80060504.c) | `fx_colour_set` | Gives the two drawing pieces of special-shot kind 8's effect their colour from the effect colour table. (name and description are a best reading, not yet confirmed) |
| [80060A04](func_80060A04.c) | `shotfx_ball_sparkcloud_init` | Prepares a cloud of up to 30 sparkles that pop up around the ball during a special-shot effect: hides them all, clears counters, straightens its orientation. |
| [80061110](func_80061110.c) | `shotfx_target_model_init` | Prepares a 3D shape with an animated picture placed on the spot a special shot is aimed at: sets its start frame and clears its animation counters. |
| [80061120](func_80061120.c) | `shotfx_target_model_draw` | Draws, each frame, the 3D shape of a special-shot effect that sits on the spot the move is aimed at, animating its picture, and says when it has finished. |
| [80061474](func_80061474.c) | `shotfx_particles_init` | Prepares a special-shot particle effect (up to 30 particles appearing over a patch of the pitch): sets its start frame and switches all particles off. |
| [80061B70](func_80061B70.c) | `shotfx_patch_corners_at_target` | Works out the four corners of the patch of pitch where the kind-24 special effect (the wall in front of the ball carrier) throws its particles, turned and placed on the spot the move is aimed at. |
| [80061D90](func_80061D90.c) | `fx_quad_edge_lengths` | Measures the four sides of a flat four-cornered effect shape lying on the pitch, and their total, so the special-shot effect of kind 24 can stretch its pictures along the edges. (name and description are a best reading, not yet confirmed) |
| [80061ED4](func_80061ED4.c) | `fx_cam_model_piece_init` | Prepares a 3D piece of special-shot effect kind 1 by setting the frame its clock starts from; the piece then appears in front of the camera, turning and changing size over time. |
| [80061EDC](func_80061EDC.c) | `fx_ball_model_tumble_draw` | Draws, each frame, the 3D piece of special-shot effect kind 1 that sits on the ball, tumbling over and growing from a start size, and says when it has finished. |
| [80062150](func_80062150.c) | `fx_pos_at_ball` | Puts an effect at the ball's current spot and sets its timer. |
| [80062194](func_80062194.c) | `shotfx_spin_model_at_ball_draw` | Each frame draws a team's 3D effect shape spinning round at the ball's spot during the common after-special effect, and says when its time is up. |
| [800623A0](func_800623A0.c) | `fx_model_piece_init` | Prepares a 3D-model piece of special-shot effect kind 1: sets its start frame and picks the model slot of the team that fired (0x10 home, 0x11 away). |
| [800627E0](func_800627E0.c) | `fx_piece_reset_0x34` | Prepares a 3D piece of a special-shot effect: sets the frame its clock starts from and puts its rotation back to straight. |
| [800640E0](func_800640E0.c) | `fx26_scrolling_tiles_init` | Prepares the big scrolling tiled picture (a 3x3 grid of picture squares, kept twice for the two screen buffers) that sweeps across the screen during the effect of special move kind 26, by choosing its picture from the effect table and setting its start frame. (name and description are a best reading, not yet confirmed) |
| [800646A4](func_800646A4.c) | `fx_sprite_piece_init_tbl` | Prepares a flat picture piece of special-shot effect kind 32: picks its picture from the effect sprite list (home or away copy) and sets its start frame. |
| [80064A14](func_80064A14.c) | `fx_sprite_piece_init` | Prepares a flat picture piece of special-shot effect kind 32 by setting the frame its clock starts from. |
| [80065D38](func_80065D38.c) | `shotfx_ring_duration_fit` | Makes the goalkeeper special's effect (kind 31) last at least as long as its glowing rings still need once the catch moment starts them. |
| [80065D94](func_80065D94.c) | `shotfx_ring_aura_draw` | Draws the glowing five-sided rings that grow and fade around the shooter, his team or the ball during special shots of kinds 13, 22 and 31. (name and description are a best reading, not yet confirmed) |
| [80067844](func_80067844.c) | `fx_particle_init_jitter` | Starts one effect particle at a given spot with a small random offset, full brightness and normal size; used by the spark/particle piece shared by several special shots. |
| [8006791C](func_8006791C.c) | `shotfx_piece_init_at_player` | Places a 3D piece of special-shot effect kind 27 on the shooter's spot, at a height from a table, with a random spin, and sets its start frame. |
| [8006A004](func_8006A004.c) | `fx_piece_reset_0x3C` | Prepares a 3D piece of a special-shot effect: sets the frame its clock starts from and puts its rotation back to straight. |
| [8006A528](func_8006A528.c) | `fx_init_at_ball` | Resets an effect's orientation and places it where the ball is now. |
| [8006AA20](func_8006AA20.c) | `shotfx_piece_init_tbl` | Prepares a 3D piece of special-shot effect kind 2 from a table, turned to match the shooter's facing direction, and sets its start frame. |
| [8006B0B4](func_8006B0B4.c) | `fx_piece_reset_0x90` | Prepares a 3D piece of special-shot effect kind 27: puts its rotation back to straight and sets the frame its clock starts from. |
| [8006C534](func_8006C534.c) | `fx_matrix_reset_28` | Puts the rotation of a 3D special-shot effect piece back to straight before it is used. |
| [8006CCF8](func_8006CCF8.c) | `fx_model_piece_init_b` | Prepares a 3D-model piece of special-shot effect kind 29: sets its start frame and picks the model slot of the team that fired (0x10 home, 0x11 away). |
| [8006CFFC](func_8006CFFC.c) | `fx_ball_glow_init` | Prepares a flat glowing picture of special-shot effect kind 7 that grows and fades on the ball, by setting its start frame. (name and description are a best reading, not yet confirmed) |
| [8006D004](func_8006D004.c) | `fx_ball_glow_step` | Draws for one frame the flat glowing picture of special-shot effect kind 7 on the ball (or a fixed spot), growing and fading between two sizes and brightnesses, and says when it is finished. |
| [8006D2B4](func_8006D2B4.c) | `fx_trail_init_6D2B4` | Prepares a special-shot effect of kind 28 made of a row of 30 small pieces: hides them all, clears its counters, sets its start frame and straightens its rotation. |
| [8006D8C4](func_8006D8C4.c) | `shotfx_goal_fx_init` | Prepares the effect of goalkeeper special kind 31 in front of the shooting team's goal (beside its keeper), switched off until the keeper's catch moment. |
| [8006D9B4](func_8006D9B4.c) | `shotfx_goal_fx_start` | Switches on the goalkeeper special effect (kind 31) at the moment the keeper catches the ball, by starting its clock at 0. |
| [8006DF1C](func_8006DF1C.c) | `fx_piece_reset_0x5C` | Prepares a 3D piece of special-shot effect kind 8: sets the frame its clock starts from and straightens its rotation. |
| [8006E4EC](func_8006E4EC.c) | `fx_piece_reset_0x5A` | Prepares a second 3D piece of special-shot effect kind 8: sets its start frame, clears two counters and straightens its rotation. |
| [8006F4D4](func_8006F4D4.c) | `fx_debris_spawn_a` | Throws one bit (like a clod or spark) of special-shot effect kind 0 from a spot with a random sideways push, random upward speed and random spin. |
| [8006F66C](func_8006F66C.c) | `fx08_quad_burst_init` | Prepares the four white 3D picture squares (kept twice for the two screen buffers) of special-shot effect kind 8, with the picture flipped, and sets their start frame. (name and description are a best reading, not yet confirmed) |
| [8006FCEC](func_8006FCEC.c) | `fx_screen_fill_init` | Prepares the full-screen colour wash of special-shot effect kind 7 by setting the frame its clock starts from. |
| [8006FCF4](func_8006FCF4.c) | `shotfx_screen_flash` | Makes the whole screen flash white during a special shot: fades in, holds, fades out. |
| [8006FE68](func_8006FE68.c) | `fx_blackout_init` | Prepares the 'stadium goes black' moment of special-shot effect kind 7 by setting its start frame and marking it not yet done. |
| [8006FE74](func_8006FE74.c) | `fx_blackout_step` | Would blank the 3D stadium to black for a moment during special-shot kind 7 and then bring it back, but the game never calls it (left-over code). |
| [800709E4](func_800709E4.c) | `fx_debris_spawn_b` | Throws one bit of the follow-up special-shot effect from a spot with random sideways push, random upward speed and random spin. |
| [80070B84](func_80070B84.c) | `fx_shooter_piece_off` | Keeps a piece of special-shot effect kind 19 switched off until the player actually kicks the ball. |
| [80070B90](func_80070B90.c) | `fx_shooter_piece_start` | Switches on a piece of special-shot effect kind 19 at the moment of the kick, starting its clock at 0 and remembering which player kicked so the effect sits on him. |
| [80070B9C](func_80070B9C.c) | `fx_shooter_rising_model_draw` | Draws, each frame, the rising 3D shape of the special pass (kind 19) on the player who has just kicked it, and says when it has finished. |
| [80071B00](func_80071B00.c) | `sprite_anim_frame_pick` | Would choose which picture of a timed flip-book sprite animation to show at a given moment (looping if allowed), but nothing in the game calls it. |
| [80071C5C](func_80071C5C.c) | `fx_anim_record_get` | Finds one 60-byte record of effect-sprite keyframes (a short header and up to six 8-byte frames) used by special-shot effect pictures. (name and description are a best reading, not yet confirmed) |
| [80071C7C](func_80071C7C.c) | `sprite_anim_get` | Finds the description of a small sprite animation (which pictures to show and for how long) by its number, for the special-shot effects. |
| [800749DC](func_800749DC.c) | `tim_clut_list_load` | Sends the colour palettes of a list of pictures into video memory. |
| [80074AA0](func_80074AA0.c) | `tim_pixels_load_at` | Copies a picture's pixels into video memory at the given spot and waits until done. |
| [80074B04](func_80074B04.c) | `tim_load` | Loads a picture from the disc archive into video memory at its own stored place. |
| [80075A64](func_80075A64.c) | `draw_box_fill` | Draws a filled coloured rectangle on screen, optionally see-through. |
| [80075AE8](func_80075AE8.c) | `draw_line` | Draws a coloured straight line on screen, optionally see-through. |
| [8008A988](func_8008A988.c) | `goal_scene_init` | When a match loads, prepares the 3D goal-celebration effect: places its 18 pieces, sets its camera view and its light. |
| [8008B1B0](func_8008B1B0.c) | `overlay_light_init` | Sets the light for the extra 3D scene: one grey light from the front-top and medium ambient light. |
| [8008B214](func_8008B214.c) | `goal_scene_light_dim_unused` | Unused: would dim the goal-scene light on a 0-31 scale (0 = normal brightness); nothing in the game calls it. |
| [8008B2B0](func_8008B2B0.c) | `goal_scene_coords_init` | Sets the starting positions of the goal-celebration effect's 18 pieces: 16 flying pieces in front of the camera and two side pieces lower down. |
| [8008B43C](func_8008B43C.c) | `coord_set_rotation` | Turns a 3D object's position frame to a given rotation, keeping where it is. |
| [8008B4C0](func_8008B4C0.c) | `overlay_model_link` | Prepares the extra 3D scene model from archive file 0x193 (which must hold exactly 18 parts), hidden until shown. |
| [8008BC6C](func_8008BC6C.c) | `overlay_objects_stop_b` | Hides the two groups of scene objects and stops background job 9 (copy used by the restart code). |
| [8008BC9C](func_8008BC9C.c) | `overlay_objects_stop_c` | Hides the two groups of scene objects and stops background job 9 (copy used at the end of a match phase). |
| [8008BCEC](func_8008BCEC.c) | `goal_scene_pieces_show` | Shows (1) or hides the 16 flying pieces of the goal-celebration 3D effect. |
| [8008BD3C](func_8008BD3C.c) | `goal_scene_side_pieces_show` | Shows (1) or hides the two side pieces of the goal-scene 3D model, which also appear on the result screen and in some special shots. (name and description are a best reading, not yet confirmed) |
| [8008C088](func_8008C088.c) | `goal_scene_side_pieces_draw_unused` | Unused: would draw only the two side pieces of the goal-scene 3D model; the game draws them with 8008BD8C instead. |
| [80093F7C](func_80093F7C.c) | `script_start` | Starts a 2D screen animation script as background task 6. |
| [80093FAC](func_80093FAC.c) | `script_is_running` | Tells whether the 2D screen animation (titles, menus, intro screens) is still playing, so a screen can wait for it to finish. |
| [80093FCC](func_80093FCC.c) | `script_task_body` | The background job behind a 2D screen animation: plays the script to the end and then ends itself. |
| [80093FF4](func_80093FF4.c) | `script_play_fresh_wait` | Clears the screen animation system, starts a 2D screen animation and waits frame by frame until it has finished, for start-up logos, the title and the 'game over' screen. |
| [80094080](func_80094080.c) | `script_play_wait` | Starts a 2D screen animation on top of what is already showing and waits until it has finished, used by the skippable title intro. |
| [80094108](func_80094108.c) | `script_reset_all` | Before a new 2D screen animation starts, stops its 9 channels, removes all 200 screen pictures and puts the pen position and pending command back to zero. |
| [80094164](func_80094164.c) | `script_channel_start` | Starts one of the 9 channels of the 2D screen animation on a given script, so menus and screens can play several animated pieces at once. |
| [800941A0](func_800941A0.c) | `script_stop` | Stops the 2D screen animation and clears its 9 channels. |
| [800941E0](func_800941E0.c) | `sprite_all_fade_out` | Makes every 2D screen object fade its colour down to nothing over a number of frames. |
| [800942A8](func_800942A8.c) | `script_channel_stop` | Stops one channel of the 2D screen animation (its pictures stay where they are). |
| [800942CC](func_800942CC.c) | `value_step_wrap` | Moves a looping screen picture one step and, when it passes its end point, puts it back at its start point, so backgrounds and banners can scroll round endlessly. |
| [80094820](func_80094820.c) | `script_pen_pos_take` | When a screen script places a new picture, takes the x/y written in the script (or, if 0x8000, keeps the current pen position), remembers it as the pen position and gives it to the picture. |
| [80095D10](func_80095D10.c) | `sprite_set_frame` | Gives a 2D screen object a picture from the current frame table (size, colours, texture place). |
| [80095E04](func_80095E04.c) | `script_cmd_unused_flag` | Screen-script command that sets (2) or clears (3) a setting nothing in the game ever reads, so it has no visible effect. |
| [80095E48](func_80095E48.c) | `sprite_draw_image` | Draws a 2D screen object as a picture, plain or scaled and rotated. |
| [80095FC8](func_80095FC8.c) | `sprite_draw_line` | Draws a 2D screen object as a coloured line. |
| [80096074](func_80096074.c) | `sprite_draw_gline` | Draws a two-colour shaded line from a 2D screen object. |
| [80096150](func_80096150.c) | `sprite_draw_box` | Draws a screen picture of the "filled box" kind: a plain coloured rectangle used for panels and bars in menus and screens. |
| [8009635C](func_8009635C.c) | `sprite_set_clear_color` | For a screen picture of the "background colour" kind, copies its (possibly fading) colour into the screen's background colour each frame, so scripts can tint or fade the whole backdrop. |
| [80096390](func_80096390.c) | `sprite_obj_clear` | Wipes a screen picture's record before a script fills it in: all zero, size 100%, and both colours set to black (0) or normal brightness (0x80000 = 128). |
| [80096400](func_80096400.c) | `sprite_set_pos` | Places 2D screen object number i at x,y. |
| [80096438](func_80096438.c) | `sprite_vec_set` | Sets one x/y pair of a screen picture (pair 0 = its position), used to move pictures by hand, e.g. the team markers on the cup bracket. |
| [80096474](func_80096474.c) | `sprite_vec_get` | Reads one x/y pair of a screen picture (pair 0 = its position), so code can nudge a picture from where it is. |
| [800964B0](func_800964B0.c) | `sprite_hide` | Hides a screen picture while remembering what kind it was, so it can be shown again (used for blinking markers and cursors). |
| [800964EC](func_800964EC.c) | `sprite_show` | Shows again a screen picture hidden by sprite_hide. |
| [80096544](func_80096544.c) | `sprite_get_clut_y` | Reads which palette row a screen picture uses, so a menu can light up the chosen option by switching it to the highlighted palette. |
| [80096598](func_80096598.c) | `sprite_set_field56` | Writes the stored number at offset 0x56 of a 2D screen object. |
| [800965C0](func_800965C0.c) | `fade_init` | Prepares the full-screen rectangle used for fades, sized to the current screen mode. |
| [80096638](func_80096638.c) | `fade_set_layer` | Chooses how deep in the drawing order the full-screen fade is drawn: during the match loading intro it is pushed back (7) so the pieces in front stay bright while the stadium fades in, then put back on top (0). (name and description are a best reading, not yet confirmed) |
| [80096644](func_80096644.c) | `fade_update` | Each frame moves the fade one step and draws the dark/light rectangle over the screen. |
| [80096710](func_80096710.c) | `fade_in_black` | Starts a fade from black back to the picture over N frames. |
| [80096760](func_80096760.c) | `fade_out_black` | Starts a fade from the picture to black over N frames. |
| [800967B4](func_800967B4.c) | `fade_in_white` | Starts a fade from white back to the picture over N frames; present in the game but never reached. |
| [80096858](func_80096858.c) | `fade_set_black` | Makes the screen fully black at once. |
| [8009688C](func_8009688C.c) | `fade_clear` | Removes any fade at once (screen fully visible). |

## player (185)

| piece | name | what it does |
|---|---|---|
| [8001501C](func_8001501C.c) | `head_model_load` | Loads one of the head models (hair and face) from the disc and fixes it on a character. |
| [80015044](func_80015044.c) | `player_head_reload` | When a player on the pitch changes (substitution) puts the new player's head model in place, and empties the replay recorder so no replay shows the wrong head. |
| [80019244](func_80019244.c) | `rosters_init_both` | Before a new competition or friendly fills the player's kept 20-man squad and copies it into his match squad, fills the opponent's squad, and sets team 0's default formation, style and camera mode. |
| [80019528](func_80019528.c) | `roster_init` | Fills a 20-player squad: numbers 0-19, the first 11 as starters, everyone with a random day-form. |
| [800195AC](func_800195AC.c) | `squad_kept_to_match_team0` | Copies the player's kept 20-man squad into team 0's match squad, marking the first 11 as starters. |
| [80019618](func_80019618.c) | `squad_match_to_kept_team0` | After a competition match copies team 0's match squad back into the player's kept squad (cards, injuries, changes carry over) and stores his formation, style and camera mode. |
| [800197B4](func_800197B4.c) | `lineup_slot_player` | Tells which player of the team file stands in a given position of a team's line-up. |
| [80019808](func_80019808.c) | `roster_condition_drift` | Between competition matches moves each of the player's 20 squad members' day-form one step up or down by chance (kept 0-4). |
| [8001C3B0](func_8001C3B0.c) | `obj_anim_change` | Switches a player to a new body animation, unless that animation is already playing. |
| [8001C704](func_8001C704.c) | `player_anim_start` | Starts a new body animation on a player (or other character) with a given speed, blend time and start frame, optionally mirrored, so every move and pose in the game can play. |
| [8001C7B4](func_8001C7B4.c) | `anim_length` | Tells how many frames a body animation lasts. |
| [8001C7E4](func_8001C7E4.c) | `anim_speed_for_frames` | Works out how fast to play an animation so that it lasts a wanted number of frames (0x100 = normal speed). |
| [8001C828](func_8001C828.c) | `anim_frames_left` | Tells how many frames a player's current animation still needs at its speed (at least 1), so a move can wait for it to finish. |
| [8001C890](func_8001C890.c) | `anim_reset` | Puts a player back on the first animation of the bank at normal speed with no blending, used when players are reset or given a new action. |
| [8001D744](func_8001D744.c) | `players_anim_blend_clear` | At every restart of play makes all 22 players show their new pose at once instead of blending in from the old one. |
| [80020548](func_80020548.c) | `shirt_number_set` | Puts a player's shirt number on his kit: points the two number polygons of his body model at that number's picture in the numbers texture, with his team's colours. (name and description are a best reading, not yet confirmed) |
| [800208CC](func_800208CC.c) | `players_body_scale_set` | Builds each player's body-size scaling (width and height) so tall, short, thin or stocky players look different on the pitch. |
| [800213DC](func_800213DC.c) | `pass_receiver_lock` | When a pass is played to a teammate, marks that teammate as his team's receiver and puts him in the "wait for the ball" action, out of the pad's control. (name and description are a best reading, not yet confirmed) |
| [8002E3B0](func_8002E3B0.c) | `player_behaviour_loop` | A player's never-ending job: looks at what he has been told to do (run, wait, tackle, shoot...) and runs the matching behaviour. |
| [8002E56C](func_8002E56C.c) | `players_load_abilities` | Copies each player's abilities (speed, acceleration, kick power, height...) from his team's data into the player on the pitch; players who are not playing are parked off the pitch. |
| [8002E7C8](func_8002E7C8.c) | `players_start_all_tasks` | Starts the behaviour job of every player who is on the pitch, then the ball's job. |
| [8002E960](func_8002E960.c) | `player_task_restart` | Restarts a player's own job with his default behaviour. |
| [8002E99C](func_8002E99C.c) | `player_task_stop` | Stops the behaviour routine of one match object. |
| [8002E9C0](func_8002E9C0.c) | `player_task_start` | Starts a behaviour routine as the job of one match object (slot 16 + object number). |
| [8002EA64](func_8002EA64.c) | `player_action_changed` | Tells whether a player was asked to change action, and takes the new action on. |
| [8002EA8C](func_8002EA8C.c) | `player_action_force` | Forces a player into a new action straight away and restarts his job. |
| [8002ED04](func_8002ED04.c) | `controlled_player_move_loop` | Behaviour 8, the player currently in control: every frame he moves by the with-ball rules if he has the ball, otherwise by the without-ball rules, until his behaviour changes. |
| [8002EDB4](func_8002EDB4.c) | `pass_to_receiver_task` | Plays a pass: the player kicks the ball to the team-mate already chosen as receiver (ahead of him if he is running into the attacking third), then goes back to normal play. |
| [8002EE78](func_8002EE78.c) | `pass_into_space_task` | Plays a pass when no team-mate is in the chosen direction: the player kicks the ball where he is aiming, then goes back to normal play. |
| [8002FB58](func_8002FB58.c) | `kick_anim_class` | Picks which kicking animation fits a pass or shot: how much the player must turn to the target, which side, and which foot he is on while running. |
| [80031254](func_80031254.c) | `dribble_stop_from_sprint` | When the player in control lets go of the direction while sprinting with the ball, he brakes hard for six frames keeping the ball at his feet. |
| [80031374](func_80031374.c) | `dribble_start_touch` | When the player in control starts running with the ball from almost standing, he taps it ahead in the chosen direction and runs after it. |
| [8003148C](func_8003148C.c) | `dribble_start_sharp_turn` | When a standing player with the ball is pushed hard to one side, he starts dribbling with a sharp turn, carrying the ball round and spinning past an opponent standing right in his way. (name and description are a best reading, not yet confirmed) |
| [800316A4](func_800316A4.c) | `dribble_turn_back` | When the player in control is running with the ball (not sprinting) and pushes the pad back behind him, he stops, swivels round with a turning touch and dribbles off the new way. |
| [800321F4](func_800321F4.c) | `dribble_sprint_touch` | While the player in control sprints with the ball, he pushes it ahead with short touches at first and longer ones after a few frames. |
| [80032610](func_80032610.c) | `dash_dribble_start` | When the player in control presses dash with the ball from almost standing, he knocks it further ahead in the chosen direction and sprints after it. |
| [8003274C](func_8003274C.c) | `dash_dribble_turn_start` | When the player in control presses dash with the ball from almost standing toward a wide angle, he plays a turning touch, pushes the ball the new way and sprints after it. |
| [800328B0](func_800328B0.c) | `dash_dribble_stride` | While the player in control dashes with the ball at speed, he kicks it ahead with a strength that depends on which step of his run he is on. |
| [800329F4](func_800329F4.c) | `player_stand_face_ball` | When the player in control without the ball is not being moved, he stands still turning to face the ball, in a ready stance if an opponent with the ball is close. |
| [80032BF0](func_80032BF0.c) | `run_stop_from_sprint` | When the player in control without the ball lets go of the direction while sprinting, he plays a skidding stop and halts exactly as it ends. |
| [80032C68](func_80032C68.c) | `dash_straight` | When the player in control without the ball holds dash straight ahead, he sprints that way, leaning to one side if he is running alongside an opponent who has the ball. |
| [80032CF8](func_80032CF8.c) | `dash_curve_slight` | When the player in control without the ball holds dash in a slightly different direction, he sprints round in a gentle curve. |
| [80032DAC](func_80032DAC.c) | `dash_curve_wide` | When the player in control without the ball holds dash in a quite different direction, he sprints round in a tighter curve. |
| [80032E60](func_80032E60.c) | `dash_cut_back` | When the player in control without the ball holds dash back the way he came, he slows, plants a side step a quarter turn round and sprints off the new way. |
| [80032FB4](func_80032FB4.c) | `run_start_straight` | When the player in control without the ball starts running from almost standing straight ahead, he sets off at a jog that way. |
| [80032FF8](func_80032FF8.c) | `run_start_curve_slight` | When the player in control without the ball starts running from almost standing at a slight angle, he jogs round in a curve toward it. |
| [80033038](func_80033038.c) | `run_start_curve_wide` | When the player in control without the ball starts running from almost standing at a wide angle, he jogs round in the same curve as for a slight angle. |
| [80033264](func_80033264.c) | `run_turnback_fast` | When the player in control without the ball is running fast and asks for the opposite direction, he brakes, spins round and runs off the other way. |
| [800332C4](func_800332C4.c) | `jog_straight` | Keeps the player in control without the ball jogging straight in the chosen direction. |
| [80033308](func_80033308.c) | `jog_curve_slight` | Makes the jogging player in control without the ball curve gently to a slightly different direction. |
| [80033348](func_80033348.c) | `jog_curve_wide` | Makes the jogging player in control without the ball curve to a quite different direction, with the same curve as the slight one. |
| [80033388](func_80033388.c) | `run_straight` | Keeps the running player in control without the ball going straight in the chosen direction. |
| [800333CC](func_800333CC.c) | `run_curve_slight` | Makes the running player in control without the ball curve to a slightly different direction. |
| [8003340C](func_8003340C.c) | `run_curve_wide` | Makes the running player in control without the ball curve to a quite different direction, with the same curve as the slight one. |
| [8003344C](func_8003344C.c) | `sprint_straight` | Keeps the sprinting player in control without the ball going straight in the chosen direction. |
| [80033490](func_80033490.c) | `sprint_curve_slight` | Makes the sprinting player in control without the ball curve to a slightly different direction. |
| [800334D0](func_800334D0.c) | `sprint_curve_wide` | Makes the sprinting player in control without the ball curve to a quite different direction, with the same curve as the slight one. |
| [80033510](func_80033510.c) | `run_turnaround` | Makes a running player brake, play the turning animation to the side of the new direction, then speed off the new way (used when the player in control asks to go back the way he came). |
| [800338B8](func_800338B8.c) | `run_pose_hold_while_dashing` | Points a player in his new running direction, starts the matching running pose and keeps it for a few frames while the sprint input stays held and nothing changes; used when a defender runs at the ball carrier. |
| [80033A28](func_80033A28.c) | `anim_wait_while_steady` | Waits for a stopping animation to finish but gives up early if the player turns too far, his run/sprint input changes or he gets a new action. |
| [80033F40](func_80033F40.c) | `player_wait_follow_facing` | Waits a few frames while the player's movement direction follows where his body faces, stopping early if his action changes. |
| [80033FC8](func_80033FC8.c) | `player_run_speed_level` | Tells how fast a running player is going, as a level from 0 (not really running) to 3 (sprinting). |
| [800340E8](func_800340E8.c) | `player_steer_to_ball_trail` | While dribbling, steers the player toward where the ball will be a few steps ahead so he catches up with his own touch, or uses a fallback touch if that needs too sharp a turn. |
| [80034824](func_80034824.c) | `player_auto_tackle_task` | When a defender is close enough to the ball carrier and no button is pressed (or the computer decides), he lunges at the ball automatically; then he cannot tackle again for 8 frames. |
| [80034AAC](func_80034AAC.c) | `tackle_duel_roll` | Rolls the dice when a defender challenges the ball carrier from the side or behind: the defender's tackling against the carrier's ball-keeping, with a penalty for bad angles, decides who wins. |
| [80034B5C](func_80034B5C.c) | `tackle_from_side` | A defender challenging the ball carrier from the side runs shoulder to shoulder with him for 11 frames, then, if still close, wins the ball (the carrier is knocked down) or misses and falls himself, by a dice roll of his tackling against the carrier's ball keeping. |
| [80034F04](func_80034F04.c) | `tackle_from_behind` | A defender challenging the ball carrier from behind follows right behind him for 11 frames, then, if still close, has a much smaller chance to win: if he wins the carrier is knocked down and the ball pops ahead, otherwise the tackler falls. |
| [8003576C](func_8003576C.c) | `lunge_tackle_contact_step` | Each frame of a lunging tackle, checks if the tackler reaches the ball: if so he steals it, knocks the carrier over sideways, cancels the carrier team's special move and keeps the ball at his own feet. |
| [80035DBC](func_80035DBC.c) | `player_knocked_down_by_tackle` | Knocks a player to the ground after an opponent tackles or charges him; if he had the ball he loses it and the tackler is counted as last to touch it. |
| [80035F08](func_80035F08.c) | `player_knocked_over_hit` | Knocks a player over after a hard hit (body collision, a goalkeeper bumping him, a hard ball); if he had the ball it goes loose, credited to the victim when the hitter was a goalkeeper. |
| [80036370](func_80036370.c) | `player_stagger_ball_poked` | When a sliding tackle pokes the ball cleanly off a player's feet, the player who had it staggers to a stop for a moment, then plays normally again. |
| [80036888](func_80036888.c) | `player_stumble` | Makes a player stumble (two animations, slowing down) after a special shot's ball bounces off him, then he plays on. |
| [800369D4](func_800369D4.c) | `player_wait_action_frames` | Waits a number of frames, stopping early if the player's action changes. |
| [80036A48](func_80036A48.c) | `wait_action_change` | Waits up to a number of frames for the player to be given a new action; says yes if it came. |
| [80037850](func_80037850.c) | `player_turn_anim_start` | When a player starts running toward his spot, turns him with a small-turn pose, or a left or right turning pose for a big turn. |
| [800378F0](func_800378F0.c) | `run_turnaround_short` | Makes a running player brake, play the short turning animation and set off in the new direction (a sharp turn on the way to his spot). |
| [80037A40](func_80037A40.c) | `run_turnaround_long` | Makes a running player brake, play the longer turning animation and accelerate the new way in two steps (used for turns of more than about 135 degrees). |
| [80038660](func_80038660.c) | `player_in_run_anim` | Tells whether a player is in one of his running animations (answers 0 for yes). |
| [800389EC](func_800389EC.c) | `take_ball_passing_by` | While a player waits for a pass or a loose ball, if the ball is low, close and about to roll past him, he takes it at once and taps it ahead the way he faces; tells the caller if he did. |
| [80038F78](func_80038F78.c) | `player_meet_incoming_ball` | Behaviour 7: the player runs to where a moving ball will arrive, waits for it and controls it, giving up as soon as someone else gets it. (name and description are a best reading, not yet confirmed) |
| [80039C10](func_80039C10.c) | `throwin_turn_to_aim` | While a player waits to take a throw-in, turns him with a side-step animation toward where he is aiming, then puts him back in the standing pose. (name and description are a best reading, not yet confirmed) |
| [8003B874](func_8003B874.c) | `player_freeze_during_special7` | During a special shot of kind 7, every other player stands still facing the ball; if the ball comes at one of them within reach and at body height, it bounces off him in a random direction and he stumbles. (name and description are a best reading, not yet confirmed) |
| [8003BD78](func_8003BD78.c) | `player_take_restart_position` | Behaviour 0: before a kick-off or other restart, puts a player straight onto his restart spot facing the right way (the kick-off partner beside the centre spot, others outside the circle), then he stands still until given a new job. |
| [8003C7BC](func_8003C7BC.c) | `player_place_around_ball` | Puts a player at a set angle and distance from the ball (for corners and other set pieces), side-stepping him round to face that way. |
| [8003CEC8](func_8003CEC8.c) | `first_time_pass_move_run` | Carries out a first-time pass: the player moves or jumps to meet the ball at the chosen moment with the chosen move and passes it on to the team-mate (or into space) without stopping it. |
| [8003D5F0](func_8003D5F0.c) | `first_time_kick_move_run` | Carries out a first-time kick: the player moves or jumps to meet the ball at the chosen moment with the chosen move and knocks it on in the chosen direction, with nobody owning it afterwards. |
| [8003DC1C](func_8003DC1C.c) | `first_time_shot_move_run` | Carries out a first-time shot (volley or header): the player meets the ball at the chosen moment and strikes it at goal; a ball arriving from the special pass is hit with the special strike instead. |
| [8003E5F0](func_8003E5F0.c) | `special_shot_bowls_player` | When a player tries to play a ball that is a powerful special shot, the shot knocks him over instead and the move is cancelled. |
| [8003F554](func_8003F554.c) | `human_shoot_button` | When the human presses shoot with the ball, starts the shot; in the opponents' half, holding the button fills the power bar (up to 16) for a stronger shot, in his own half he shoots at once. |
| [80046320](func_80046320.c) | `special_move_steer_loop` | While a special move with the ball is running (forward juggling, kind 11, or the ball pose, kind 13), lets the human steer the player with the d-pad, or turns a computer player toward the goal he attacks. |
| [80046FC0](func_80046FC0.c) | `special_pass_receiver_wait` | Job given to the team-mate chosen to receive the special pass of kinds 3, 8 and 18: he holds still in his job for up to 30 frames until the passer switches him to receiving the ball, then his normal behaviour takes over. |
| [80048678](func_80048678.c) | `players_start_block_special` | When play restarts during a kind-7 special, gives every player on the pitch the stand-and-block behaviour; because of an original slip player number 7 is always left out. (name and description are a best reading, not yet confirmed) |
| [800487F8](func_800487F8.c) | `special05_run_and_volley` | Special move kind 5 (off-ball, teams 3, 7, 13): the player stops, then runs to meet the loose ball where it will arrive and strikes it first time at goal. |
| [80048A98](func_80048A98.c) | `pass_chain_receiver_wait` | Job given to each team-mate who receives a pass in the automatic pass-chain special (kind 19): he turns to face the ball, stops standing, and waits up to 30 frames to be switched to receiving it before his normal behaviour takes over. |
| [80048E44](func_80048E44.c) | `special_aura_holder_pose` | For special kind 13: the player with the ball turns to it and holds his pose for a quarter of a second, while the special knocks down opponents who come close in front of him. (name and description are a best reading, not yet confirmed) |
| [80049B68](func_80049B68.c) | `special_keeper_wall_stance` | Special kind 31: the team's own goalkeeper takes a blocking stance and stands still for up to about 5 seconds while the special lasts. |
| [80049C68](func_80049C68.c) | `special31_keeper_catch` | Special move kind 31 (keeper, Germany and Saudi Arabia): the moment the goalkeeper catches the ball he holds it in his hands with the catch animation, the special camera shot plays, and when the effect ends play goes on. |
| [8004AB98](func_8004AB98.c) | `special_tackle_charge_hit` | For the charging-tackle special (kind 22), checks whether the charging player has reached anyone: then he slows down, the ball is knocked loose if that player had it, and outfield players are knocked over. (name and description are a best reading, not yet confirmed) |
| [8004AD18](func_8004AD18.c) | `special_shockwave_user_pose` | During the shockwave special (kind 27) the player who used it stands still and cannot be picked while the ball is loose (at most 1.5 seconds), then plays on. (name and description are a best reading, not yet confirmed) |
| [8004B000](func_8004B000.c) | `player_stumble_lose_ball` | Makes a player hit by the shockwave special stumble: he stops, and if he had the ball it pops away from him, then he gets up. |
| [8004B47C](func_8004B47C.c) | `player_stats_boost` | Multiplies two abilities of one player on the pitch by a factor (x1.6 for a power-up, x1.0 to restore). |
| [8004B548](func_8004B548.c) | `player_target_to_formation_spot` | At a restart, sends a player to his formation spot by making it his run target. |
| [8004B974](func_8004B974.c) | `player_stop_stand` | Stops a player dead on the spot and puts him in his standing pose (animation 0), used whenever a behaviour ends with him standing still. (name and description are a best reading, not yet confirmed) |
| [8004BD78](func_8004BD78.c) | `player_kick_ball` | If the player has the ball he kicks it away with a plain kick (three kinds) and the ball becomes free; also used for the short throw at a throw-in. (name and description are a best reading, not yet confirmed) |
| [8004BE78](func_8004BE78.c) | `special_move_knock_ball_ahead` | During two special dribbling moves, the player knocks the ball ahead of himself (a lofted knock, or the curling special flight) so he can sprint after it and collect it again. |
| [8004BF44](func_8004BF44.c) | `player_kick_charged` | If the player has the ball he kicks it with the power charged by holding (or, at a throw-in, mashing) the button, in one of five styles. (name and description are a best reading, not yet confirmed) |
| [8004C090](func_8004C090.c) | `player_lob_to_point` | If the player has the ball he lobs it in an arc onto a spot (a team-mate's position); used at a throw-in when a special move is chosen, to feed the team-mate who performs it. |
| [8004C174](func_8004C174.c) | `player_shoot_basic` | If the player has the ball he takes an ordinary shot (three kinds) and the match is told a shot happened. (name and description are a best reading, not yet confirmed) |
| [8004C26C](func_8004C26C.c) | `player_shoot` | The player shoots at goal in one of seven ways, including special shots 6 (bouncing) and 0x1D (dead straight); way 0x12 is the strike of a ball in the air and works even if nobody owns it. (name and description are a best reading, not yet confirmed) |
| [8004C580](func_8004C580.c) | `player_kick_unowned_unused` | Unused leftover: would make a player kick the ball with a preset strength without checking he has it; nothing in the game ever calls it. |
| [8004C604](func_8004C604.c) | `player_pass_to_teammate` | The player turns toward a team-mate, plays the passing move and passes the ball to him; this is the normal pass when he has the ball. |
| [8004C788](func_8004C788.c) | `player_first_time_kick` | When the ball arrives loose, the player hits it first time: a pass to a team-mate or a kick into space. (name and description are a best reading, not yet confirmed) |
| [8004C890](func_8004C890.c) | `player_hit_loose_ball` | When the ball is loose (coming through the air), the player meets it and knocks it on in a direction or toward a spot, with a strength from his ball-control stat; nobody owns it afterwards. (name and description are a best reading, not yet confirmed) |
| [8004C940](func_8004C940.c) | `player_strike_loose_ball_at_goal` | When the ball is loose (coming through the air), the player meets it with a strike at goal; also the finishing strike of two special moves. (name and description are a best reading, not yet confirmed) |
| [8004D3C0](func_8004D3C0.c) | `obj_launch_to_ball_forecast_unused` | Would set a player moving (and jumping if needed) so that in a given number of frames he reaches the ball's future position, stopping a set distance short of it; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) |
| [8004D524](func_8004D524.c) | `player_run_to_ball_point` | Sets a player running so that a point beside his body meets the ball where it will be in N frames (to collect or touch it on the run). |
| [8004D648](func_8004D648.c) | `obj_jump_to_point_in_frames` | Sends an object to a point so it arrives in N frames, with an optional jump height. |
| [8004D734](func_8004D734.c) | `move_to_point_in_frames` | Turns a character toward a point and sets his speed so he gets there in the given number of frames. |
| [8004D994](func_8004D994.c) | `obj_set_target_on_pitch` | Sets where a player is heading, kept inside the pitch. |
| [8004DD58](func_8004DD58.c) | `anim_wait_end` | Waits frame by frame until a character's current animation has finished, unless it is a looping one. |
| [8004DDB0](func_8004DDB0.c) | `anim_wait_frame` | Waits until a player's animation reaches a given frame. |
| [8004DDFC](func_8004DDFC.c) | `player_run_anim_set_speed_unused` | Unused leftover: would start the normal running animation (0x30) and set speed, top speed and acceleration; nothing in the game calls it. |
| [8004DE70](func_8004DE70.c) | `player_sprint_anim_set_speed` | Starts the fast running animation (0x34) and sets the player's speed, top speed and acceleration, e.g. when he sprints after the ball. (name and description are a best reading, not yet confirmed) |
| [8004DEE4](func_8004DEE4.c) | `player_run_anim_set_accel` | Starts the normal running animation (0x30) and sets top speed and acceleration, leaving the current speed alone so he speeds up smoothly. (name and description are a best reading, not yet confirmed) |
| [8004DF48](func_8004DF48.c) | `player_run_anim_keep_stride` | Switches a player to another running animation starting on the same step of his stride, so the change of pace looks seamless. |
| [8004E038](func_8004E038.c) | `run_anim_matching_start_frame` | Gives the frame a new running animation should start on so it continues on the same foot as the player's current run or kick move. |
| [8004E104](func_8004E104.c) | `run_anim_start_frame` | When a running player switches to another running animation, picks the frame to start it on so his stride stays on the same foot. |
| [8004E1D0](func_8004E1D0.c) | `run_cycle_phase` | Tells where a player is in his 24-frame running cycle, mirrored for the other-foot animation. |
| [8004E264](func_8004E264.c) | `player_return_to_routine` | After an interruption (stumble, loose-ball chase...) sends a player back to normal play: keepers restart their full routine, outfield players go back to computer play or to the human's control if the pad was driving them. |
| [8004E2F4](func_8004E2F4.c) | `anim_start_by_run_phase` | Starts a dribbling cut move in the version that fits the step the running player is on, waiting a frame when his current step can't link into it. |
| [8004ED28](func_8004ED28.c) | `obj_brake_to_anim_end` | Sets a player's slowing-down so that he comes to a stop exactly when his current animation ends. |
| [8004F4F8](func_8004F4F8.c) | `obj_in_attacking_half` | Tells whether an object (player or ball) is in the half of the pitch that the given team attacks, i.e. the opponents' half (0 = yes, -1 = no). |
| [8004F564](func_8004F564.c) | `ball_trap_task` | The job a player runs to bring a loose ball under control (stop it with a ball-control move), then he goes back to his normal behaviour. |
| [8004F69C](func_8004F69C.c) | `player_knocked_by_ball` | Knocks a player over when a ball he can't control hits him: forward if he faces the way the ball travels, otherwise thrown backwards, and he can't be picked meanwhile. |
| [8004F7B4](func_8004F7B4.c) | `player_start_ball_trap` | Sends a player to trap a loose ball (action 0x13), unless the ball is a special kick that can't be trapped. |
| [80050080](func_80050080.c) | `ball_wait_while_touching` | Waits a number of frames as long as this player is still the last to touch the ball; gives up (-1) if someone else touches it. |
| [80051094](func_80051094.c) | `obj_brake_and_wait` | At the end of a trap move slows the player down (sharply, or just down to a cap) and waits a few frames. |
| [80073F70](func_80073F70.c) | `player_apply_requested_action` | Makes a player start at once the action he was asked to do and restarts his behaviour. |
| [80074068](func_80074068.c) | `player_set_action` | Gives a player a new behaviour; on request it also stops him dead, resets his animation and restarts his job so the change is immediate. |
| [80074590](func_80074590.c) | `pass_receiver_lock_team0_unused` | A left-over copy of the pass-receiver lock for team 0 only (marks the player as team 0's receiver and takes him off the pad); nothing in the game calls it. |
| [800745C4](func_800745C4.c) | `pass_receiver_lock_team1_unused` | A left-over copy of the pass-receiver lock for team 1 only (marks the player as team 1's receiver and takes him off the pad); nothing in the game calls it. |
| [800745F8](func_800745F8.c) | `one_two_receiver_set_team0` | When a team-0 player plays the special pass (pass kind 2), locks the team-mate receiving it into a first-time return pass to the passer (a one-two). (name and description are a best reading, not yet confirmed) |
| [8007462C](func_8007462C.c) | `one_two_receiver_set_team1` | When a team-1 player plays the special pass (pass kind 2), locks the team-mate receiving it into a first-time return pass to the passer (a one-two). (name and description are a best reading, not yet confirmed) |
| [800746D0](func_800746D0.c) | `marked_players_release` | Frees both teams' specially marked players (one-two receiver or set-piece player) at a stoppage or when the pass watch ends. |
| [800746F8](func_800746F8.c) | `marked_player_release_team0` | Frees team 0's marked player (one-two receiver or set-piece player): back to the human if he is the one being controlled, otherwise to the computer. |
| [800747C4](func_800747C4.c) | `marked_player_release_team1` | Frees team 1's marked player (one-two receiver or set-piece player): back to the human if he is the one being controlled, otherwise to the computer. |
| [80078D68](func_80078D68.c) | `player_face_get` | Gives which face picture a player wears (byte 0 of his record), so each footballer gets his own face on the 3D model. |
| [80078D8C](func_80078D8C.c) | `player_record_position_get` | Tells a player's playing position (0 keeper, 1 defender, 2 midfielder, 3 forward; low half of byte 1 of his record), shown as the icon next to his name. |
| [80078DB0](func_80078DB0.c) | `player_left_footed_get` | Says whether a player kicks with his other (left) foot (high half of byte 1 of his record), which mirrors his kicking, dribbling and run-up moves. (name and description are a best reading, not yet confirmed) |
| [80078DD8](func_80078DD8.c) | `player_head_model_get` | Gives which 3D head a player has (byte 2 of his record), loaded onto his body model so players look different. |
| [80078DFC](func_80078DFC.c) | `player_skin_tone_get` | Gives a player's skin colour (byte 3 of his record), choosing one of 12 colour palettes for his face and limbs. |
| [80078E20](func_80078E20.c) | `player_body_size_get` | Turns a player's body byte (height in 6 bits, build in 2 bits) into the two sizes his 3D body is drawn with on the pitch. |
| [80078EE0](func_80078EE0.c) | `player_stat_05_scaled` | Turns byte 5 of a player's record (the fourth rating shown on the player screen) into a 115-255 value; nothing in the game calls it. (name and description are a best reading, not yet confirmed) |
| [80078F10](func_80078F10.c) | `player_dribble_chase_speed_get` | Turns a player's byte 6 into the speed he uses when he pushes the ball ahead and runs after it while dribbling. (name and description are a best reading, not yet confirmed) |
| [80078F7C](func_80078F7C.c) | `player_speed_get_8f7c` | Works out a player's top running speed from his speed rating and his team's strength level, so he runs at the right pace on the pitch. |
| [80079038](func_80079038.c) | `player_ball_speed_get` | Turns a player's byte 9 into how fast he runs while he has the ball. (name and description are a best reading, not yet confirmed) |
| [800790A4](func_800790A4.c) | `player_speed_get` | Gives a player's running speed without the ball from his record (byte 10), raised or lowered by his team's strength level. |
| [80079160](func_80079160.c) | `player_shot_power_get` | Gives a player's shooting power (byte 11 of his record), which makes his normal shots fly faster. |
| [80079184](func_80079184.c) | `player_volley_power_get` | Gives a player's power when he strikes a ball that is still in the air straight at goal (byte 12 of his record), making those first-time shots faster. (name and description are a best reading, not yet confirmed) |
| [800791A8](func_800791A8.c) | `player_pass_power_get` | Gives a player's passing strength (byte 14 of his record), which makes his ground passes and first-touch kicks travel faster. (name and description are a best reading, not yet confirmed) |
| [800791CC](func_800791CC.c) | `player_shot_curve_get` | Gives how much a player's shots and lofted kicks bend in the air (byte 15 of his record, through a table). |
| [80079200](func_80079200.c) | `player_keep_ball_get` | Gives a field player's strength at keeping the ball when an opponent tackles him (byte 16 of his record). |
| [80079224](func_80079224.c) | `player_tackle_get` | Gives a field player's tackling strength, his chance of winning the ball from the player who has it (byte 17 of his record). |
| [80079248](func_80079248.c) | `keeper_run_speed_get` | Gives a goalkeeper's running speed when he moves to stop a shot (byte 16 of his record), raised or lowered by his team's strength level. |
| [800792C4](func_800792C4.c) | `keeper_dive_reach_get` | Gives how far sideways a goalkeeper can reach when he dives for a shot (byte 17 of his record), scaled by his team's strength level. (name and description are a best reading, not yet confirmed) |
| [80079340](func_80079340.c) | `player_jump_reach_get` | Gives how high a player can reach for a ball in the air compared with his own height (byte 18 of his record), scaled by his team's strength level. (name and description are a best reading, not yet confirmed) |
| [800793BC](func_800793BC.c) | `keeper_catch_chance_get` | Gives a goalkeeper's chance (0-255) of going for a clean catch on a hard close shot instead of a punch or block (byte 19 of his record), scaled by his team's strength level. (name and description are a best reading, not yet confirmed) |
| [80079470](func_80079470.c) | `player_name_get` | Gives the name of a player on the pitch, as stored in his team's data file. |
| [80079490](func_80079490.c) | `player_stats_get` | Gives the data record (abilities) of a player on the pitch, from his team's data file. |
| [800794EC](func_800794EC.c) | `player_off_status_get` | Tells whether a player of the 22 has left the pitch (0 = playing, 2 = taken off or sent off), so he is not built or picked. |
| [80079650](func_80079650.c) | `player_position_get` | Tells the playing position of a player in a team's line-up (0 = goalkeeper, then 1-3 for the outfield roles). |
| [80079678](func_80079678.c) | `player_rating_a` | Gives the first of six ability ratings on the player data screen: 0 for goalkeepers, byte 7 for defenders, and the better of byte 7 and shooting power for midfielders and forwards. (name and description are a best reading, not yet confirmed) |
| [80079720](func_80079720.c) | `player_rating_b` | Gives the second ability rating on the player data screen: byte 8 for field players, the average of dive reach and jump reach for goalkeepers. (name and description are a best reading, not yet confirmed) |
| [800797A4](func_800797A4.c) | `player_rating_c` | Gives the third ability rating on the player data screen: catching for goalkeepers, passing for defenders and midfielders, passing plus beating the keeper for forwards. (name and description are a best reading, not yet confirmed) |
| [80079898](func_80079898.c) | `player_rating_d` | Gives the fourth ability rating on the player data screen: byte 5 of the record, the same way for every position. (name and description are a best reading, not yet confirmed) |
| [800798C0](func_800798C0.c) | `player_rating_speed` | Gives the fifth ability rating on the player data screen, the player's speed: running speed for keepers, best of running-with-ball and running speed for defenders/midfielders, running-with-ball for forwards. (name and description are a best reading, not yet confirmed) |
| [80079988](func_80079988.c) | `player_rating_f` | Gives the sixth ability rating on the player data screen: for goalkeepers the average of their four keeper skills, for defenders tackling, for forwards ball-keeping, for midfielders the better of the two plus one. (name and description are a best reading, not yet confirmed) |
| [8007B70C](func_8007B70C.c) | `player_past_attack_line` | Tells whether a player has gone far enough up the pitch toward the goal he attacks (0 = yes, -1 = not yet). |
| [8007BA2C](func_8007BA2C.c) | `pass_heading_or_cross` | Gives the direction a player passes: when he is far up the pitch it becomes a cross into the penalty area (marked with a flag), otherwise his stick or computer aim. |
| [800878B4](func_800878B4.c) | `kick_charge_start` | Starts a team's kick-charge meter for this player at zero and shows its little blue bar; holding the button then fills it (up to 16) to make his kick faster and higher. (name and description are a best reading, not yet confirmed) |
| [800878F0](func_800878F0.c) | `shot_power_charge_78f0` | Each frame a player keeps charging a kick (shoot button held in the attacking half, also in pass and dribble moves), raises his team's shot-power gauge by one step per frame (up to 16) so the coming shot is stronger. |
| [80087958](func_80087958.c) | `shot_power_gauge_get` | Gives how full a team's shot-power gauge is (0-16), filled while the shoot button is held in the attacking half; it makes the shot faster and higher. |
| [800886EC](func_800886EC.c) | `hud_player_tag_draw` | Draws a player's name and his position icon (keeper/defender/...) on the match overlay. |
| [80093E4C](func_80093E4C.c) | `scene_sort_team0_by_ball` | Before an in-play scene, lists team 0's outfield players (leaving out the scene's two stars) from nearest to farthest from the ball, so the script can call on "the nearest team-mate". |
| [80093EE4](func_80093EE4.c) | `scene_sort_team1_by_ball` | Same as for team 0 but for team 1: lists its outfield players (minus the scene's two stars) from nearest to farthest from the ball for the scene script. |

## match (142)

| piece | name | what it does |
|---|---|---|
| [80014C94](func_80014C94.c) | `load_both_team_data_call` | Just loads the data files of the two teams playing (wrapper used by the match loader). |
| [80014F88](func_80014F88.c) | `load_pitch` | Loads the football pitch for the match: its textures and its 3D model into scene slot 0. (name and description are a best reading, not yet confirmed) |
| [80014FBC](func_80014FBC.c) | `load_stadium_variant` | Loads one of three looks of the stadium (textures and model into scene slot 1) plus two sets of five small identical props. (name and description are a best reading, not yet confirmed) |
| [800150B4](func_800150B4.c) | `load_keeper_kit` | Loads one goalkeeper's kit: its picture and its 3D body, for the home or the away side. |
| [80015118](func_80015118.c) | `load_referee` | Loads the referee: his picture and his 3D body. (name and description are a best reading, not yet confirmed) |
| [80015144](func_80015144.c) | `load_team_kit_players` | Loads a team's kit picture and the 3D body of its 10 outfield players, in its first or second kit, for the home or the away side. |
| [80015460](func_80015460.c) | `load_anim_bank` | Loads the players' body-animation bank (archive file 0xF3, 196 KB) and remembers where it is. |
| [800159D0](func_800159D0.c) | `match_kill_tasks` | Stops for good all background jobs of the match and all player jobs. |
| [80015A48](func_80015A48.c) | `match_pause_tasks` | Freezes the match (once): its main jobs and every player job. |
| [80015AA4](func_80015AA4.c) | `match_resume_tasks` | Unfreezes the match after a pause. |
| [8001A130](func_8001A130.c) | `player_yellow_card` | Shows a player a card after a foul: a first card is just recorded (at most 5 booked players per team); a second card sends him off, using one of the team's 3 allowed sending-offs. |
| [8001A288](func_8001A288.c) | `player_red_card` | Sends a player straight off after a very bad foul (a straight red card), unless his team has already had 3 players sent off. |
| [8001A714](func_8001A714.c) | `match_scene_setup` | Prepares the stadium look before play: the waving flags, the weather, the background colour, the light angle for the special setting, the overlays, and normal ball size. (name and description are a best reading, not yet confirmed) |
| [80021070](func_80021070.c) | `period_end_whistle` | Blows the referee's whistle that ends a period (two blasts at half time, three at the end of the match) and stops all the match jobs and special shots. |
| [80021388](func_80021388.c) | `half_time_break` | At half time (and between the two halves of extra time) shows the half-time banner and the score screen, then fades out and gets both teams ready for the next half. |
| [800228BC](func_800228BC.c) | `restart_goal_kick` | Runs a goal kick: stops play, cancels special shots, puts the ball at the corner of the goal area, gives the goalkeeper control, shows the goal-kick caption and camera, then lets play restart when he kicks. |
| [80022AA8](func_80022AA8.c) | `throw_in_taker_pick` | Picks who takes a throw-in: the first of three players named by the formation data who is on the pitch, otherwise a fourth fallback player. |
| [80022BDC](func_80022BDC.c) | `restart_throw_in` | Runs a throw-in: stops play, cancels special shots, puts the ball on the sideline where it went out, picks the thrower and gives him control, shows the throw-in caption and camera, then lets play restart when the ball is thrown. |
| [80022DF0](func_80022DF0.c) | `match_pause_for_restart` | Freezes the play jobs and every player while a corner or free kick is set up again (when the kicker was changed). |
| [80022E40](func_80022E40.c) | `match_resume_for_restart` | Lets the play jobs and the players move again after a corner or free kick was set up again. |
| [800236F8](func_800236F8.c) | `match_event_wait` | Waits up to a number of frames for anything to happen in the match (pass, shot, foul, goal, ball out...) and remembers what it was. |
| [80023774](func_80023774.c) | `match_event_listen_stop` | At the end of each period stops listening to match events and frees any player locked for a pass or set piece. |
| [800237AC](func_800237AC.c) | `restart_prepare` | Gets ready for any stoppage (goal, throw-in, corner, goal kick, free kick, keeper holding the ball, shoot-out): records its kind, stops two match jobs and hands the outfield players to the computer. |
| [8002380C](func_8002380C.c) | `restart_play_on` | Lets play start again after a stoppage, with the referee's whistle when asked. |
| [80023864](func_80023864.c) | `match_period_reset` | Resets the match for the start of a half, extra-time half or shoot-out round: nobody controlled or on the ball, clock back to zero with the length from the options, added time drawn, ball on the centre spot. |
| [800239BC](func_800239BC.c) | `match_reset_score` | Sets both goal counts and both penalty-shootout counts back to 0 and resets the special-shot gauges. |
| [80023A10](func_80023A10.c) | `match_event_wait_any` | Reads the waiting match events and stops at the first one of three given kinds (for example the kick-off pass). |
| [80023ADC](func_80023ADC.c) | `match_wait_event_keep_shape` | Waits frame by frame for one of three match events while the teams keep moving into shape. |
| [80023B44](func_80023B44.c) | `set_piece_wait_kick` | During a corner keeps the teams moving into shape and waits for the kicker to pass, kick or shoot, but gives up if the kicker is changed so the corner can be set up again. |
| [80023C10](func_80023C10.c) | `match_event_listen_start` | Empties the list of waiting match events and starts listening for new ones. |
| [80023C30](func_80023C30.c) | `match_event_clear` | Throws away all waiting match events. |
| [80024438](func_80024438.c) | `shootout_record_kick` | Writes in the penalty shoot-out table whether the current kick was scored or missed. |
| [80024750](func_80024750.c) | `keeper_hold_watch` | While the goalkeeper holds the ball, watches for a few frames whether a goal is scored or the ball goes over the goal line, and notes which. |
| [80024814](func_80024814.c) | `restart_whistle_and_pause` | Blows the referee's whistle at the start of a restart (goal kick, throw-in, corner or free kick) and holds the action for about half a second around a short screen effect before the ball is placed. (name and description are a best reading, not yet confirmed) |
| [80024B1C](func_80024B1C.c) | `teams_refresh_for_restart` | Before play restarts applies any line-up changes (substitutions), reloads the players changed, resets players and ball, sets each team's attitude from the score, and picks the player each controller moves. (name and description are a best reading, not yet confirmed) |
| [800253B0](func_800253B0.c) | `kickoff_setup` | Prepares a kick-off: picks the kicker of the team starting, gives him control and sets the kick-off shape. |
| [80025488](func_80025488.c) | `player_nearest_center` | Finds the player of a team whose place on the pitch is closest to the centre spot (the one who takes the kick-off). |
| [80025520](func_80025520.c) | `kickoff_partner_pick` | At a kick-off picks the team-mate who stands with the kick-off taker in the centre circle: the outfield player (other than the taker) whose kick-off place is closest to the centre spot. |
| [80025B5C](func_80025B5C.c) | `penalty_shootout_setup` | For the penalty shoot-out puts the ball on the spot and lines up the outfield players of both teams along the halfway line. |
| [80026070](func_80026070.c) | `player_attack_dir` | Tells which way a player's team is attacking (flips when the teams change ends). |
| [800265BC](func_800265BC.c) | `offside_line_compute` | Finds the offside line: the outfield player of the given team deepest towards his own goal (or the ball if deeper). |
| [800269A4](func_800269A4.c) | `offside_player_involved` | Checks the players caught offside and returns the first one who actually plays the ball, remembering his spot for the free kick. |
| [80026B18](func_80026B18.c) | `offside_reset` | Clears the offside list and puts the offside line back behind the goal. |
| [800292D4](func_800292D4.c) | `attack_dir_of_side_in_play` | Tells which way the team that has the restart / play is attacking. |
| [80029A40](func_80029A40.c) | `pitch_clamp_x` | Keeps a player's planned position along the length of the pitch inside the field after adding his personal offset, so the team shape never puts anyone past the goal line. |
| [80029A84](func_80029A84.c) | `pitch_clamp_y` | Keeps a player's planned position across the width of the pitch inside the touchlines after adding his personal offset. |
| [8002BD8C](func_8002BD8C.c) | `replay_buffer_alloc` | While a match loads, reserves the 45 KB memory block that records the last 120 frames for the action replay (also borrowed as scratch space to unpack one model). |
| [8002BDC0](func_8002BDC0.c) | `replay_buffer_reset` | Empties the action-replay recorder so it starts recording from scratch. |
| [8002C3E0](func_8002C3E0.c) | `replay_wait_or_skip` | During the goal replay waits a number of frames, but stops at once if the player presses Start or Cross to skip. |
| [8002C978](func_8002C978.c) | `replay_set_start` | Chooses where a short action replay begins: a given number of frames before the newest recorded one. |
| [8002CB98](func_8002CB98.c) | `match_freeze` | Freezes the match for the pause menu or an action replay: stops the clock and all match jobs and remembers the game mode. |
| [8002CC28](func_8002CC28.c) | `match_unfreeze` | Ends a pause or replay: shows the newest recorded frame, puts every player and the ball back exactly as they were and lets the match run again. |
| [8002CCC0](func_8002CCC0.c) | `replay_show_current` | Would show on the pitch the newest recorded replay frame; the finished game never calls it (left-over). |
| [8002CE28](func_8002CE28.c) | `replay_record_frame` | Every frame writes the position and pose of all 22 players and the ball, plus who has the ball and the special-shot effect state, into the action-replay recorder, keeping the last 120 frames (2 seconds). |
| [8002D4DC](func_8002D4DC.c) | `replay_step_forward` | Moves the action replay one frame forward, saying when it has reached the end. |
| [8002D524](func_8002D524.c) | `replay_step_back` | Moves the action replay one frame backward, saying when it has reached the start. |
| [8002D640](func_8002D640.c) | `match_state_save` | Saves the positions and states of the 22 players and the ball, plus ball owner, controlled players and running special shots, so the match can be put back exactly after a pause or replay. |
| [8002D810](func_8002D810.c) | `match_state_restore` | Puts back the saved positions and states of the 22 players and the ball, plus ball owner and controlled players. |
| [8002D9D4](func_8002D9D4.c) | `replay_last_special_ids` | Left-over code never used by the game: would read from the newest replay frame which special shot each team had running. (name and description are a best reading, not yet confirmed) |
| [8002DA30](func_8002DA30.c) | `objects_move_all` | Each frame moves every player on the pitch (speed, direction, jumping and landing), then moves the ball and recomputes where it will go. |
| [8002E6C8](func_8002E6C8.c) | `match_objects_reset` | Resets all players and the ball to a standing start, reloads the players' abilities and clears who is marked on the ball. |
| [8002E844](func_8002E844.c) | `match_kill_object_tasks` | Stops the jobs of the 24 match objects except number 22. |
| [8002E894](func_8002E894.c) | `match_pause_object_tasks` | Freezes the jobs of the 24 match objects except number 22. |
| [8002E8E4](func_8002E8E4.c) | `match_resume_object_tasks` | Unfreezes the jobs of the match objects that are in use, except number 22. |
| [8002E9EC](func_8002E9EC.c) | `match_event_push` | Posts a match event (what happened, which player, extra) for the referee and the match flow to read. |
| [8003C6B4](func_8003C6B4.c) | `keep_out_of_restart_circle` | At kick-off keeps every player except the taker outside the circle around the restart spot (the centre circle). |
| [80044690](func_80044690.c) | `special_gauge_reset` | At the start of a match sets both teams' special-shot bars to half (50 out of 100), clears their special shots and saves the normal colour palettes. |
| [800446E0](func_800446E0.c) | `special_gauge_fill` | Adds a little to both teams' special-shot bars every second of the match clock (twice as fast from minute 40), up to full. |
| [80044728](func_80044728.c) | `special_gauge_spend` | Takes from the shooting team's special-shot bar the price of the special shot it just used. |
| [80044F18](func_80044F18.c) | `special_shots_cancel` | Cancels the special shots running for both teams (all of them, or all but two kinds that must finish), and stops their effects. |
| [80045058](func_80045058.c) | `special_marks_clear` | Clears both teams' special-shot marks. |
| [800459B8](func_800459B8.c) | `special_shot_start` | Starts a special shot for a player: records which shot and who, and starts its picture effect. |
| [80045ADC](func_80045ADC.c) | `special_shot_finish` | Ends a team's special shot: if its effect was still on, starts the follow-up effect when that shot has one, then clears the marks. |
| [80045DF4](func_80045DF4.c) | `replay_special_end_normal` | In a replay, when a recorded special shot ends normally, plays its closing effect (if that shot has one) and puts the normal colours back. |
| [80045EA0](func_80045EA0.c) | `replay_special_end_interrupted` | In a replay, when a recorded special shot was cut short (player knocked down, keeper caught it), plays its interrupted-ending effect (if any) and puts the normal colours back. |
| [80045FC8](func_80045FC8.c) | `ball_shown_no_special` | Tells whether the ball should be visible: answers 0 while either team is doing a special of kind 7, 14 or 16 (the ball is hidden then), otherwise 1. |
| [80046018](func_80046018.c) | `special_kind_shows_ball` | Tells whether a team's current special kind leaves the ball visible (every kind except 7, 14 and 16, which hide it). |
| [80046050](func_80046050.c) | `special_kind7_active` | Tells whether either team is doing a special of kind 7 (during which players stand and block, and the ball is hidden). |
| [80046804](func_80046804.c) | `special_shot_family_get` | Gives the kind of special shot a player's team is doing (twin at 80046830 gives the other team's). |
| [80048244](func_80048244.c) | `special_dribble16_timer` | Ends the kind-16 special dribble after 2 seconds (pause not counted) or as soon as the player loses the ball, clearing his special state and the ball's special mark. (name and description are a best reading, not yet confirmed) |
| [800482E8](func_800482E8.c) | `special_spin_dribble_start` | Starts special kind 16: the player whirls round for half a second, faster and faster, and if he still has the ball he sets off with it in special mode (ball hidden) for up to 2 seconds. (name and description are a best reading, not yet confirmed) |
| [80048A44](func_80048A44.c) | `special_pass_receiver_pos` | Gives the pitch position of the team-mate receiving the ball in the pass special (kind 8), so its effect can be drawn on him. (name and description are a best reading, not yet confirmed) |
| [80049478](func_80049478.c) | `special_charge_knockdown` | Special kind 15: the player bursts forward with the ball, and for about half a second everyone close to him (except goalkeepers) is knocked over. (name and description are a best reading, not yet confirmed) |
| [800495D4](func_800495D4.c) | `special_steer_run` | Special kind 12: the player runs with the ball in special mode and keeps steering, with the pad if human or toward the goal if computer, until the special ends. (name and description are a best reading, not yet confirmed) |
| [8004ADD4](func_8004ADD4.c) | `special_shockwave` | Special kind 27 (without the ball): a shockwave that for 1.5 seconds makes every outfield player standing near the user stumble (whoever has the ball loses it), ending early once the ball changes hands. (name and description are a best reading, not yet confirmed) |
| [8004B1B4](func_8004B1B4.c) | `team_powerup_reapply` | When the players' abilities are reloaded (for example after a substitution), tells a running team power-up special to apply its x1.6 boost again to the fresh values. |
| [8004B1C0](func_8004B1C0.c) | `special_team_powerup` | A special that boosts the whole team's abilities by 60% for about 7.5 seconds, then puts them back. |
| [8004B380](func_8004B380.c) | `special_player_powerup` | A special that boosts the controlled player's abilities by 60% for up to 5 seconds, moving the boost when control switches. |
| [8004B4F8](func_8004B4F8.c) | `special_keeper_catch_timer` | Ends the goalkeeper's catch-everything special (kind 30) after 5 seconds. |
| [8004ED80](func_8004ED80.c) | `ball_touch_history_reset` | Forgets who touched the ball last (and the special shot of the touch before) at a goal or restart, so the next goal's scorer and assist are not taken from old play. |
| [8004F690](func_8004F690.c) | `ball_trap_cooldown_reset` | Clears the short wait (16 frames) that stops players from automatically trapping a loose ball right after someone touched it, when the match scene is set up. |
| [800514D0](func_800514D0.c) | `special_fx_task_end` | Last step of a special-shot effect task: turns the 3D stadium drawing back on and ends the task. |
| [800514F8](func_800514F8.c) | `special_fx_task` | Background task (slot 10 home, 11 away) that plays the on-screen effect of the special shot a team just started, running the effect routine of that shot's kind. |
| [800515CC](func_800515CC.c) | `special_fx_followup_task` | Background task that plays the after-effect of a team's special shot when it finishes, if that shot has one. |
| [800561AC](func_800561AC.c) | `special19_kick_mark` | When a player kicks the ball on during special shot kind 19, remembers who kicked it and tells that team's kind-19 effect to flash and play its sound. |
| [80058B30](func_80058B30.c) | `special31_keeper_catch_signal` | When a goalkeeper doing special kind 31 grabs the ball, tells his team's kind-31 effect to burst and play its sound. |
| [800596C8](func_800596C8.c) | `team_special_fx_load` | Before a match, loads the special-shot effect picture and 3D models of one team (home or away) so its special-shot effects can be drawn. |
| [800598AC](func_800598AC.c) | `special_fx_is_frozen` | Tells whether a team's special-shot effects must stand still: while the game is paused, or while the other team's special-shot camera scene is playing. |
| [80059910](func_80059910.c) | `special_fx_frame_get` | Reads the current frame number of a team's running special-shot effect, so the action replay can record it. |
| [8005994C](func_8005994C.c) | `special_fx_frame_set` | Stores the current frame number of a team's running special-shot effect (0 at start, 0xFFFF when it ends) for the action replay. |
| [8005D040](func_8005D040.c) | `bounce_shot_hit_mark` | Marks which of the three bounces of the bouncing special shot (kind 6) just happened, so its effect draws a burst at that spot. |
| [80071A74](func_80071A74.c) | `special_fx_routine_get` | Tells which of the 34 effect routines and which of its 3 versions plays for a special shot number (shot id / 3 and shot id mod 3). |
| [80071AA0](func_80071AA0.c) | `special_followup_fx_get` | Tells which effect routine and setting play as the follow-up effect of a special shot (two columns; the game always asks for the second). |
| [80079534](func_80079534.c) | `load_both_team_data` | Loads the data files of the two teams playing and keeps them for the match. |
| [80086B04](func_80086B04.c) | `match_clock_tick` | Moves the match clock forward while the ball is in play, fills the special-shot gauges, and tells whether the half still has time left. |
| [80086BEC](func_80086BEC.c) | `match_hud_reset` | Clears the match overlay before play: the four overlay pictures, the caption and the queue of on-screen notices. |
| [80086C1C](func_80086C1C.c) | `match_hud_draw` | Draws the whole match overlay every frame: score, team names, time, controlled-player tags (or the penalty-shootout board), team bars and caption. |
| [80086CB8](func_80086CB8.c) | `hud_score_draw` | Draws the score (like 2-1) at the top-left, home side first, capped at 99. |
| [80086E50](func_80086E50.c) | `hud_digit_sprite_set` | Points a little sprite at the picture of one digit of the score/time font. |
| [80087358](func_80087358.c) | `hud_controlled_players_draw` | Draws the name tags of the two players the controllers are moving, at the bottom left and right. |
| [80087774](func_80087774.c) | `shootout_mark_scored_draw` | Draws the "scored" mark in one box of the penalty-shootout board. (name and description are a best reading, not yet confirmed) |
| [80087814](func_80087814.c) | `shootout_mark_missed_draw` | Draws the "missed" mark in one box of the penalty-shootout board. (name and description are a best reading, not yet confirmed) |
| [80087984](func_80087984.c) | `hud_shot_power_bar_draw` | Draws, for about half a second after the button is pressed, the blue shot-power bar of a team under the top of the screen, growing with how long the shoot button is held. |
| [80087AB0](func_80087AB0.c) | `special_gauge_bars_init` | Prepares the two teams' special-shot gauge bars of the match overlay (two copies each, one per screen buffer) as shaded rectangles. |
| [80088848](func_80088848.c) | `match_event_announce_current` | Shows the caption for a match moment (half time or full time) for the team currently in charge of play. |
| [80088870](func_80088870.c) | `match_event_announce` | For a match moment (kick-off after goal, throw-in, foul, offside, free kick, goal kick, corner, penalty, half time, full time) shows its caption picture and adds it to the match statistics. |
| [8008944C](func_8008944C.c) | `prematch_setup_start` | While the match is loading, starts as background job 7 the pre-match team setup (formation, style, substitutions for both players) and then puts everyone on the pitch. |
| [80089484](func_80089484.c) | `prematch_setup_task` | Background job that runs the pre-match team setup screen, then applies the substitutions chosen there for both teams and puts players and ball at their kick-off spots. |
| [800897D8](func_800897D8.c) | `result_goals_by_period_draw` | Writes on the result screen how many goals each team scored in each period (two halves, two extra-time halves, penalties), with -- for periods not played. |
| [8008A748](func_8008A748.c) | `team_attitude_update_unused` | Unused copy that only re-picks both teams' attitude from score and match time; nothing in the game calls it. |
| [8008A930](func_8008A930.c) | `goal_scene_start` | After a normal goal, starts background job 9 that plays the goal celebration: the goal jingle, the flying 3D goal effect, the new score and the scorer's name. |
| [8008A958](func_8008A958.c) | `goal_scene_stop` | Ends the goal celebration: hides all its 3D pieces and stops background job 9. |
| [8008BC44](func_8008BC44.c) | `own_goal_scene_start` | After an own goal, starts background job 9 with the own-goal version of the celebration. |
| [8008EAA8](func_8008EAA8.c) | `match_options_apply` | Before each match decides weather, day or night, golden-goal extra time, penalty shoot-out and vibration: from the Options in a friendly, by the rules of the Cup, League or Knockout otherwise. |
| [8008EC30](func_8008EC30.c) | `match_weather_time_set` | Sets the match's look from two choices, weather and day/night: which stadium lighting set, rain or not, and the sky colour. (name and description are a best reading, not yet confirmed) |
| [8008ED20](func_8008ED20.c) | `scene_variant_random` | Rolls a random match setting: 0 most of the time (60%), otherwise 1 or 2 (20% each). |
| [8008ED60](func_8008ED60.c) | `goal_net_setup` | At match start gets the goal net ready so it can bend when the ball hits it (just calls goal_net_init). |
| [8008ED80](func_8008ED80.c) | `injury_time_pick` | Chooses at random how many minutes of added time (1 to 5) the half will last beyond 45. |
| [80091F94](func_80091F94.c) | `goal_scorer_record` | Records a goal with its scorer for the captions and the goal list: team, scorer's number, kind of shot, period, minute, distance and assisting player. |
| [8009208C](func_8009208C.c) | `own_goal_record` | Records an own goal: counts it for the team that benefits in the current period, with no scorer and no assist. |
| [8009211C](func_8009211C.c) | `match_stats_count` | Adds one to a team's match statistic (fouls, offsides, free kicks, corners or penalties) shown on the statistics screen. (name and description are a best reading, not yet confirmed) |
| [800921EC](func_800921EC.c) | `match_stats_count_shot` | Adds a shot to the match statistics: one to the team's shot count and one to the kicker's personal tally, and starts the short just-shot timer. |
| [80092288](func_80092288.c) | `match_stats_count_any_unused` | A left-over general version of the match statistics counter (kind 0 = shot with the kicker's tally, kinds 1-7 = the other columns); nothing in the game calls it. |
| [800923EC](func_800923EC.c) | `goal_list_add` | Adds the goal just scored to the match records: the team's goals for the period, the goal list with the running score (up to 32 goals) and, unless it was carried in, takes it off the scorer's missed-shot tally. (name and description are a best reading, not yet confirmed) |
| [800925D0](func_800925D0.c) | `debug_cheat_task` | Developer cheat loop left in the game: buttons fill both special-shot gauges, add goals, jump the match clock or pause tasks. |
| [80092988](func_80092988.c) | `match_scene_play` | Starts a scripted match scene (kick-off intro, winner's or draw celebration, end of match, half time) and, for most of them, waits until it ends or the player skips it with Start/Cross; says whether it was skipped. |
| [80092BA0](func_80092BA0.c) | `match_scene_task` | Background job that plays a scripted match scene (kick-off, goal, period end, restarts) and then gives control back to the match. |
| [80092BE8](func_80092BE8.c) | `match_scene_stop` | Ends a scripted match scene (kick-off intro, goal celebration, card, end of half): stops the scene job, the two helpers that switch which player each controller moves, and the players' own jobs, so normal play can be set up again. |
| [80093AB4](func_80093AB4.c) | `scene_actor_activate` | In a scripted match scene (goal, card, kick-off), turns the script's actor code into the real player, referee or star of the scene and switches him on so he appears and moves in the scene. |
| [80093BFC](func_80093BFC.c) | `scene_nearest_mate_get` | In a scripted match scene, picks "the n-th nearest team-mate to the ball" of the team in charge or of the other team, so extra players (e.g. those who run to hug the scorer) are chosen by where they stand. |
| [80093C74](func_80093C74.c) | `scene_actor_resolve` | In a scripted match scene, turns the script's actor code into the real player or ball number without switching it on, so later commands can move or turn an actor already present. |
| [80093CF4](func_80093CF4.c) | `players_reset_for_scene` | Stops all 22 players and the ball, pulls anyone outside the pitch back inside, and leaves nobody controlling the ball. |

## ai (121)

| piece | name | what it does |
|---|---|---|
| [80018544](func_80018544.c) | `group_simulate_match` | Decides the result of a match between two computer teams: team strength plus a random 0-15, higher wins. |
| [800255DC](func_800255DC.c) | `keeper_hold_shape` | When the goalkeeper has caught the ball, puts both teams into the formation shape for "keeper holding the ball" and moves them there. |
| [800263E8](func_800263E8.c) | `nearest_of_ten_players_to_point_unused` | Would find which of ten players (from a given number, e.g. one team's outfield players) stands closest to a spot on the pitch; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) |
| [80026BE4](func_80026BE4.c) | `team_ai_plan_reset` | Resets one team's AI plan (the 16 tactical values the formation script sets, its mode and a distance), optionally restarting its decision timer and its aim from the attacked goal to the ball. (name and description are a best reading, not yet confirmed) |
| [80026CAC](func_80026CAC.c) | `formation_buffers_alloc` | Reserves the two 13.5 KB memory blocks that hold each team's formation data and marks both as "no formation loaded yet". |
| [800270F0](func_800270F0.c) | `formation_zone_set` | Chooses the formation shape both teams take for a situation (kick-off, free kick, zone of the pitch) and resets their tactics. |
| [80027284](func_80027284.c) | `team_positions_update` | Moves the planned positions of both teams, one as the side with the ball and one as the defending side, by running each team's formation script. |
| [80028D4C](func_80028D4C.c) | `formation_coord_decode` | Turns a 2-byte packed pitch coordinate from the formation data into a game position. |
| [80028D64](func_80028D64.c) | `player_set_run_route` | The team-tactics script uses it to give an off-ball player a loop of four points to keep running through (for example a decoy or overlapping run), turned around for the team attacking the other way. |
| [80028ECC](func_80028ECC.c) | `player_set_formation_spot` | The team-tactics script uses it to send an off-ball player to one fixed spot of the team shape, turned around for the team attacking the other way. |
| [80028F70](func_80028F70.c) | `player_set_target_offset` | Sends an idle or roaming player to a spot at a given distance from where the play restarted, kept inside the pitch. |
| [800290B8](func_800290B8.c) | `player_target_follow_ball` | Moves a player's target to the ball plus his own fixed offset, kept inside the pitch. |
| [80029158](func_80029158.c) | `ai_score_situation` | The team-tactics script asks it whether the score is level, one goal up, two or more up, one down or two or more down for the player's team, so the computer can change shape with the score. |
| [80029234](func_80029234.c) | `zone_has_player` | The team-tactics script asks it whether a player stands inside one of the 40 pitch zones (opcode 0x16 for its own team, 0x17 for the opponents); in practice it only ever looks at the team's player number 1. |
| [80029AC8](func_80029AC8.c) | `pitch_zone_bounds` | Gives the edges of one pitch zone (8 lengthways x 5 across) as seen by the given player's team. |
| [80029B94](func_80029B94.c) | `formation_zone_update_fwd` | Works out in which of the 40 pitch zones the ball is and, if it changed, makes all players pick their new formation place. |
| [80029CE8](func_80029CE8.c) | `formation_zone_update_rev` | Same as the zone update but for the team playing towards the other goal (zones counted from the other end). |
| [8002E0E8](func_8002E0E8.c) | `obj_predict_position` | Works out where a moving player or the ball will be after a number of frames if it keeps its direction and speeds up or slows down as now. |
| [8002E21C](func_8002E21C.c) | `predict_position_from` | Forecasts where a player will be after a number of frames if he speeds up from his current speed with his own acceleration and top speed, for a special-shot move. (name and description are a best reading, not yet confirmed) |
| [8002E340](func_8002E340.c) | `obj_predict_speed` | Works out how fast a player will be going after a number of frames if he keeps accelerating or slowing as now. (name and description are a best reading, not yet confirmed) |
| [80030B24](func_80030B24.c) | `opponent_nearest_ball` | Finds the opposing outfield player closest to the ball (within reach), or nobody. |
| [80030BCC](func_80030BCC.c) | `carrier_chase_side` | For a player close to an opponent who has the ball, tells whether he is chasing him from the side or behind rather than standing between him and the goal, and whether the ball is in front, to the left, to the right or behind him (0 = not chasing). (name and description are a best reading, not yet confirmed) |
| [80036DFC](func_80036DFC.c) | `player_free_play_move` | Behaviour 2 and 3 of a computer-controlled player: keeps moving him toward his current target spot, choosing to stand, turn on the spot, walk, jog, run or sprint (always sprinting in behaviour 3) with the right animations and turns, so the team keeps its shape and makes its runs. |
| [80037BE0](func_80037BE0.c) | `move_anim_until_class_changes` | Lets a player's movement animation play to the end, but if his distance/angle situation to his target changes or he gets a new action, switches him to a given animation and reports it. |
| [80037CE0](func_80037CE0.c) | `player_idle_until_situation_changes` | Keeps a player standing on his spot until his situation (distance and direction to his target) changes, checking again after a random reaction time that is longer when the ball is far away. |
| [80038080](func_80038080.c) | `target_near_ball` | Sets the player's run target to a spot next to the ball (from his own list of spots) and tells how far it is. |
| [800380E8](func_800380E8.c) | `player_aim_waypoint` | Picks one of the player's planned points on the pitch as his current target and tells how far away it is. |
| [800383E0](func_800383E0.c) | `run_route_leg` | Keeps a player running one leg of his tactical run (a decoy or overlapping run through four points), easing his turn into the new direction, until he gets near the point or is given a new job. |
| [8003868C](func_8003868C.c) | `ball_straight_at_player_check_unused` | A left-over check, switched off in the finished game, that would tell whether the ball is flying straight at a player through the middle of the pitch; it always answers "no". |
| [80039314](func_80039314.c) | `player_deep_on_wing_unused` | Would tell whether a player is far back in his own half (beyond a given distance toward his own goal) and out wide near a touchline; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) |
| [800393C8](func_800393C8.c) | `tackle_angle_class` | Tells from which side a defender comes at the ball holder: 0 face to face, 1 from the side, 2 from behind; this picks the kind of challenge. |
| [8003BCB4](func_8003BCB4.c) | `ball_within_reach` | Tells whether the ball is close enough for the player to touch it, a bit further when it is to his side, and never while a deflection is already happening. |
| [8003C8C8](func_8003C8C8.c) | `first_time_pass_move_find` | Looks along the ball's predicted flight for the best moment and body move (volley, chest or header type) to pass it first time to a team-mate, or in the pad direction; gives the move, the frame and the direction, or -1 if none fits. |
| [8003CAD8](func_8003CAD8.c) | `first_time_kick_move_find` | Looks along the ball's predicted flight for the best moment and body move to knock it first time in a given direction (a clearance or a kick into space); gives the move, the frame and the direction, or -1. |
| [8003CC98](func_8003CC98.c) | `first_time_shot_move_find` | Looks along the ball's predicted flight for the best moment and body move to shoot it first time at goal (volley or header), with different moves near the goal and far from it; gives the move, the frame and the direction, or -1. |
| [8003F800](func_8003F800.c) | `player_deep_in_attack_half` | Tells whether a player stands deep in the half his team attacks (beyond about 55% of the way to the goal), noted when a pass is made. |
| [8003F954](func_8003F954.c) | `opponent_kicker_to_block_find` | Finds the opposing team's controlled player when he is near and in the middle of a kick, so this player can throw himself in the way to block it. (name and description are a best reading, not yet confirmed) |
| [80040B84](func_80040B84.c) | `ai_ball_holder_choose_action` | Decides what a computer player with the ball does next: a special shot first, otherwise shoot, charged kick or pass as allowed by his team's behaviour record, or keep dribbling. |
| [80041450](func_80041450.c) | `ai_special_shot_try` | Lets a computer player roll the dice on using one of his (up to 3) special shots, with a chance that depends on where the ball is on the pitch and how close the opponents are. |
| [800415E0](func_800415E0.c) | `ai_offball_special_try` | Decides whether a computer player without the ball uses one of his team's three off-ball special moves (slots 4-6, kinds 21-32), with chances by pitch zone and boosted or cut by how close he is to the ball. |
| [80041C10](func_80041C10.c) | `ai_dribble_sprint_choose` | Decides whether a computer player with the ball sprints: only when an opponent is chasing close by and none stands in his path, and then only by a chance from his team's behaviour record. |
| [80042390](func_80042390.c) | `ai_cross_into_box` | Lets a computer player with the ball loft a charged kick into the area in front of the goal he attacks when a team-mate is waiting there, choosing the least crowded of nine landing spots (or, when still far away, a long kick toward that area). |
| [80042B74](func_80042B74.c) | `ai_count_blockers_toward` | Counts how many opponents stand between a computer player and the team-mate he wants to pass to. |
| [80043198](func_80043198.c) | `ai_shot_power_by_goal_distance` | Chooses how long a computer player holds the shoot button (so how strong the shot is) from his distance to the goal, with a small random wobble. |
| [80043240](func_80043240.c) | `ai_kick_power_by_distance` | Chooses the power of a computer player's charged kick from the distance to cover, with a small random wobble. |
| [800432DC](func_800432DC.c) | `ai_aim_like_pad` | Points a computer player's aim as if he pressed one of the 8 d-pad directions, turned with the camera and mirrored for the team playing the other way. |
| [80043344](func_80043344.c) | `opponent_in_special_dribble` | Tells a computer player whether the opposing team's controlled player is in the middle of a special dribble move, so the computer can hold back instead of rushing in. |
| [8004339C](func_8004339C.c) | `ai_close_down_heading` | Works out which way a computer defender should run to close down the opponent with the ball: if the carrier is coming straight at him he aims a little to one side to cut him off, otherwise he runs on an intercept course. (name and description are a best reading, not yet confirmed) |
| [80043504](func_80043504.c) | `ai_press_ball_carrier` | While the other team has the ball in open play, decides how a computer defender goes after it: near the ball he uses one of three pressing styles set by his team's tactic, farther away he runs flat out to where the carrier will be a quarter of a second later. (name and description are a best reading, not yet confirmed) |
| [80044038](func_80044038.c) | `opponent_keeper_is_down` | Tells whether the other team's goalkeeper is lying on the ground (out of action); a computer player near the ball then becomes twice as keen to shoot. |
| [80044374](func_80044374.c) | `tackle_side_or_reach_check_unused` | Would tell whether a player stands to the side of the ball carrier (1), or failing that is within tackling reach of the ball (2), else 0; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) |
| [8004441C](func_8004441C.c) | `team_press_delay_reset` | Sets how long a computer team waits before it starts pressing the ball carrier: long for weak teams, short for strong ones, plus a random bit. (name and description are a best reading, not yet confirmed) |
| [8004448C](func_8004448C.c) | `ai_path_to_keeper_clear` | Tells a computer player with the ball whether he is near enough to the opposing goalkeeper and nobody stands in between, i.e. he has a free run at goal. (name and description are a best reading, not yet confirmed) |
| [80044604](func_80044604.c) | `opponent_near_ball` | Tells whether any opposing outfield player who is still on his feet is closer to the ball than a given distance; the computer uses it to decide whether to try a special shot. |
| [80045F4C](func_80045F4C.c) | `special_shot_catchable_phase` | Tells the goalkeeper whether the special shot coming at him is in its final phase (shots 0, 7 and 0x1D from their second phase, the bouncing shot 6 on its last bounce), when he must wait and catch it standing instead of diving. (name and description are a best reading, not yet confirmed) |
| [8004871C](func_8004871C.c) | `ai_first_time_shot_wait` | While a kicked ball is flying to a computer player, keeps him turned toward the goal he attacks until it arrives and, as soon as a shot is possible, sets up a first-time shot. (name and description are a best reading, not yet confirmed) |
| [8004B888](func_8004B888.c) | `angle_from_own_goal` | Gives the direction from the player's own goal to a point. |
| [8004B8DC](func_8004B8DC.c) | `attack_heading` | Gives the facing that points toward the goal the player's team is attacking. |
| [8004B908](func_8004B908.c) | `dist2_to_attacked_goal` | Measures how far (squared) a player is from the goal his team attacks. |
| [8004D324](func_8004D324.c) | `steer_around_player_unused` | Unused leftover: would bend a player's run around a standing player found in front of him; nothing in the game calls it. |
| [8004D8C8](func_8004D8C8.c) | `onside_target_x` | If a player of the attacking team is beyond the offside line, gives him a spot just back on the right side of it, so his off-ball runs do not leave him offside. |
| [8004D9F8](func_8004D9F8.c) | `move_to_point_avoid_ball_unused` | Unused leftover: would send a player to a spot, pushed away from the ball if too close; nothing in the game calls it. |
| [8004DB10](func_8004DB10.c) | `player_side_of_x` | Tells whether a player is beyond or short of a line across the pitch, seen from his own team's direction of play (used when picking where to throw the ball). |
| [8004DB44](func_8004DB44.c) | `wait_players_settle` | Before a throw-in or a goalkeeper's release, waits (up to one second) until no other outfield player near the ball is still running. |
| [8004DC8C](func_8004DC8C.c) | `players_settled_check` | Each frame, after a short countdown, says whether every other player near the ball has stopped, so a restart can be taken. |
| [8004E218](func_8004E218.c) | `player_team_has_restart` | Tells whether a player's team is the one that was given the current restart (kick-off, free kick, throw-in...), 0 = yes, -1 = no. |
| [8004E420](func_8004E420.c) | `last_holder_is_teammate` | Tells whether the last player who had the ball is on this player's team. |
| [8004E690](func_8004E690.c) | `most_advanced_teammate_x` | Gives how far up the pitch the most advanced team-mate of a player stands, so the computer won't try a move from level with him inside the box. |
| [8004E7B0](func_8004E7B0.c) | `nearest_of_ten_to_point` | Finds which of 10 players (one team) is closest to a point, and how far. |
| [8004E86C](func_8004E86C.c) | `opponent_nearest_ball_any` | Finds the opposing outfield player closest to the ball with no distance limit, so a computer ball carrier can see who is pressing him. |
| [8004E904](func_8004E904.c) | `count_opponents_near` | Counts how many opposing players are within a given distance of a spot. |
| [8004E9A8](func_8004E9A8.c) | `teammate_in_box` | Tells whether another team-mate stands inside a box around a point. |
| [8004E9F8](func_8004E9F8.c) | `opponent_in_box` | Tells whether an opponent stands inside a box around a point. |
| [8004EA4C](func_8004EA4C.c) | `team_player_in_box` | Tells whether any player of a group (except one) is inside a rectangle on the pitch. |
| [8004EB10](func_8004EB10.c) | `players_in_box_list` | Lists the players of a group (except one) standing inside a rectangle on the pitch and says how many. |
| [8004EBE4](func_8004EBE4.c) | `players_in_box_get` | Gives the n-th player from the list made by players_in_box_list. |
| [8004EC00](func_8004EC00.c) | `opponents_block_direction` | Checks whether any opposing outfield player near the ball stands in the chosen direction, so the computer knows if a pass, run or shot that way is blocked (0 = blocked, -1 = clear). |
| [8004F194](func_8004F194.c) | `heading_to_intercept_owner` | Gives the direction a player should run to cut off the ball carrier (aiming where he will be), except when a human carrier is in the middle of a special move: then he keeps his current direction. |
| [8004F594](func_8004F594.c) | `shot_incoming_at_keeper` | Tells whether a fast ball is flying towards a goalkeeper close enough for him to deal with it, so no outfield team-mate tries to trap it. |
| [8004F808](func_8004F808.c) | `ball_auto_trap_chooser` | Each frame while the ball is loose, picks for each team the one player who should go and trap it (the last toucher, the team's chosen receiver, or the first outfield player able to reach it) and sends him. |
| [80050024](func_80050024.c) | `ball_at_player_feet` | Tells whether the ball is low and right at a player's feet (or he is already marked as touching it), used to make it bounce off him when no proper trap move fits. |
| [80073428](func_80073428.c) | `player_behind_ball` | Tells whether a player is caught on the wrong side of the ball (further from the goal under attack than the ball), so the switching helper moves control to someone better placed. |
| [80073D54](func_80073D54.c) | `control_mark_cpu` | While play is live, makes a player the computer team's key player: he runs the same behaviour as a human-driven player but the computer decides for him, with fresh reaction timers. |
| [80073EE8](func_80073EE8.c) | `control_give_team0_cpu` | Moves the computer's key player on team 0 to another player (team 0 driven by the computer). |
| [80073F2C](func_80073F2C.c) | `control_give_team1_cpu` | Moves the computer's key player on team 1 to another player (team 1 driven by the computer). |
| [80073FB4](func_80073FB4.c) | `outfield_to_computer` | Hands every outfield player (goalkeepers excluded) to the computer's normal behaviour and unplugs them from the controllers. |
| [80074010](func_80074010.c) | `players_idle_to_computer` | When a restart is taken, lets every player still standing in his restart position go back to normal computer play. |
| [800740FC](func_800740FC.c) | `outfield_restart_positions` | For a restart, either sends every outfield player at once to his restart position (arg 1) or asks them all to resume normal computer play (other arg). |
| [800741B4](func_800741B4.c) | `outfield_wait_all_normal` | Checks whether every outfield player is back in normal computer play, nudging any that are not. |
| [80074224](func_80074224.c) | `keepers_task_restart` | Restarts both goalkeepers' behaviour from scratch and drops any ball marker held by them, before a restart. (name and description are a best reading, not yet confirmed) |
| [800743DC](func_800743DC.c) | `pass_target_find` | Finds the best team-mate to pass to in the direction a player is facing (within about 45 degrees, not too close, not too far), never the goalkeeper. |
| [80074420](func_80074420.c) | `pass_target_scan` | Looks through ten team-mates and picks the best one to receive a pass in a given direction: free to take control, not too close and not too far from the ball, roughly in that direction, the nearest and most in line winning. |
| [80079440](func_80079440.c) | `player_beat_keeper_chance_get` | Gives the chance (140-254 out of 256) that a computer player running at the goalkeeper picks a clever way round him instead of a random direction (byte 20 of his record). (name and description are a best reading, not yet confirmed) |
| [8007D02C](func_8007D02C.c) | `receiver_run_heading` | Guesses which way a pass receiver will run: at the goal he attacks when he is already near it, otherwise straight up the pitch. |
| [8007D0C8](func_8007D0C8.c) | `pass_lead_scale_unused` | Would scale how far ahead of a running team-mate a pass is aimed, by distance and by angle; an unused twin of pass_lead_scale_by_dist_angle that the shipped game never calls. |
| [8007D194](func_8007D194.c) | `pass_lead_scale_by_dist_angle` | Scales how far ahead of a running team-mate a pass is aimed: the further away he is and the more his run crosses the ball's line, the smaller the lead (from about 3.8 times down to 0.4), with a second table for the special/second kind of pass. |
| [8007D2D8](func_8007D2D8.c) | `pass_lead_point` | Works out the spot just ahead of a running team-mate where a pass should meet him, kept inside the pitch. |
| [8008059C](func_8008059C.c) | `keeper_wait_anim_or_kick_choice` | While the goalkeeper holds the ball, waits a given number of frames (or until his current move ends) but stops at once if the player has chosen how to release the ball, and returns that choice. |
| [800818E0](func_800818E0.c) | `keeper_position_move_pick` | Chooses the goalkeeper's next positioning move: stand still, turn to face the ball, a small, medium or long step depending on how far his spot is and how far the ball is, a side-step, or a backpedal when the spot is behind him. (name and description are a best reading, not yet confirmed) |
| [80081AD8](func_80081AD8.c) | `keeper_continue_move` | Lets a goalkeeper keep doing his current positioning move (small step or backpedal) for as long as the move chooser still picks that same move, breaking off at once if he must react to the ball. |
| [80081E18](func_80081E18.c) | `keeper_wait_move_start` | Lets the goalkeeper finish the start of a positioning move, giving up (returns -1) if the chosen move changes, his state changes or he must react to the ball. |
| [80081F30](func_80081F30.c) | `keeper_turn_around_jog` | When a jogging goalkeeper must head the opposite way, makes him brake and pivot, then sets off jogging in the new direction, unless he has to react to the ball. |
| [800820A8](func_800820A8.c) | `keeper_turn_around_run` | When a running goalkeeper must head the opposite way, makes him brake and pivot, then sets off at full run in the new direction, unless he has to react to the ball. |
| [80082258](func_80082258.c) | `keeper_hold_choose_kick_task` | While the goalkeeper holds the ball, waits up to 3 seconds for the human to choose a pass, kick or keeper special throw (then lets him charge its power), or for a computer keeper waits for the players to settle and picks the long kick. |
| [80082390](func_80082390.c) | `ball_in_keeper_box` | Tells whether the ball is inside the penalty area the goalkeeper defends. |
| [80082428](func_80082428.c) | `keeper_box_margin` | Measures how far the goalkeeper is inside his penalty area (distance to its nearest edge), so that after catching the ball while rushing out he stops before leaving it. |
| [800824B8](func_800824B8.c) | `keeper_watch_and_react` | Lets the goalkeeper watch the ball for some frames and, the moment he must act, makes him catch, dive one of four ways, or come out. |
| [80082994](func_80082994.c) | `keeper_may_rush_out` | Tells whether the goalkeeper may run out at the ball carrier: yes if the ball is in his small goal area or already very close to him. (name and description are a best reading, not yet confirmed) |
| [80082A5C](func_80082A5C.c) | `ball_frames_to_point` | Estimates how many frames the ball needs to reach the spot the goalkeeper plans to intercept it (so he knows if he must act now). |
| [80082DC8](func_80082DC8.c) | `keeper_attackers_far` | Tells the goalkeeper whether every opposing outfield player on the pitch is at least a given distance from him and from the ball, so he can choose a calmer save. (name and description are a best reading, not yet confirmed) |
| [800835EC](func_800835EC.c) | `keeper_first_reachable_ball_frame` | Looks through the ball's forecast for the first moment (from frame 4) when the ball, low enough to catch and inside his own end near the goal, will be within the distance the goalkeeper can run by then. |
| [800837FC](func_800837FC.c) | `keeper_target_set_clamped` | Sets where the goalkeeper should go, never letting it go past the goal line. |
| [80083830](func_80083830.c) | `keeper_ball_meet_point_set` | Chooses the spot where the goalkeeper goes to meet the ball (the first point he can reach in time, the nearest point of the ball's path, where it crosses his goal line or where it passes level with him) and says whether he can get there. (name and description are a best reading, not yet confirmed) |
| [80085E54](func_80085E54.c) | `keeper_ball_clear_of_attackers` | Tells the goalkeeper whether no opposing attacker can get to or deflect the ball before it reaches him (-1), so he can commit to a dive; 0 means an attacker is close enough to play it. (name and description are a best reading, not yet confirmed) |
| [80086004](func_80086004.c) | `ball_forecast_enters_own_goal` | Looks through the ball's 48-frame forecast for the first moment it will be inside the player's own goal (past the line, between the posts, under the bar) and says which frame. |
| [80086544](func_80086544.c) | `keeper_knocked_back` | Throws the goalkeeper backwards off his feet when the ball is too strong to hold, then lets him get back up facing the other way. |
| [80086620](func_80086620.c) | `keeper_try_catch` | The goalkeeper tries to grab the ball: if the shot can be held (or he snatches it from a player) he becomes the owner, knocking the old owner down; otherwise he is thrown back. |
| [800868AC](func_800868AC.c) | `keeper_restart_role` | Tells the goalkeeper logic who took the last restart: his own team (0), the other team (1), or nobody any more because the ball has since rebounded off the frame (2). (name and description are a best reading, not yet confirmed) |
| [800868E4](func_800868E4.c) | `ball_path_cross_goal_line` | Works out where the ball's flight will cross the player's own goal line and, if that is within the goal mouth reach, sets it as the goalkeeper's spot to get to. |
| [800869E4](func_800869E4.c) | `ball_path_level_with_keeper` | Works out where the ball's flight passes level with the goalkeeper (across the pitch at his own sideways position) and, if that spot is just in front of his goal line, sets it as the spot to get to. |
| [8008A8E8](func_8008A8E8.c) | `player_tactical_role` | Gives the tactical role number of a player on the pitch (0-10 team 0, 11-21 team 1), used by the team-movement scripts to pick his chance of going along. (name and description are a best reading, not yet confirmed) |

## ball (120)

| piece | name | what it does |
|---|---|---|
| [8001AC70](func_8001AC70.c) | `ball_scale_set` | Sets how big the ball is drawn; used to make the ball swell for a few frames at the start of the fast straight special shot. |
| [80023EA8](func_80023EA8.c) | `ball_pos_save` | Remembers where the ball is now (to put it back there later). |
| [80023ED4](func_80023ED4.c) | `ball_restore_saved_pos` | Puts the ball back still on the remembered spot with nobody owning it. |
| [80025608](func_80025608.c) | `ball_place_throw_in` | Puts the ball still on the sideline where it went out and sets both teams' shapes for the throw-in. |
| [800259EC](func_800259EC.c) | `ball_place_goal_kick` | Puts the ball still at the corner of the goal area for a goal kick and sets the goal-kick shape. |
| [80025A88](func_80025A88.c) | `ball_place_free_kick` | Puts the ball still on the spot of the foul (or of the offside) for a free kick and sets the free-kick shape. |
| [80025AEC](func_80025AEC.c) | `ball_place_penalty` | Puts the ball still on the penalty spot and sets the penalty shape. |
| [80026098](func_80026098.c) | `ball_in_attacked_box` | Tells whether the ball is inside the penalty area that a player's team attacks. |
| [8002BA0C](func_8002BA0C.c) | `ball_dist2_to_foot` | Gives how far (squared) the ball is from the foot of the player whose foot is being tracked, or a huge value for any other player. (name and description are a best reading, not yet confirmed) |
| [8002BA94](func_8002BA94.c) | `ball_dist2_to_hand` | Gives how far (squared) the ball is from the hand of the player whose hand is being tracked (a goalkeeper or a thrower), or a huge value for any other player. |
| [8002BB1C](func_8002BB1C.c) | `ball_near_foot` | Tells whether the ball is within a given distance of the tracked player's foot, so a tackle or dive knows it touched the ball. (name and description are a best reading, not yet confirmed) |
| [8002BB48](func_8002BB48.c) | `ball_near_hand` | Tells whether the ball is within a given distance of the tracked player's hand, so a goalkeeper knows he can grab it. |
| [8002DB80](func_8002DB80.c) | `ball_path_refresh` | After a kick, recomputes the ball's predicted path and remembers where it will first land. |
| [8002DBE4](func_8002DBE4.c) | `ball_move_step` | Moves the ball one frame: curve, forward roll, up and down with gravity, bounce on the ground, slowing down. |
| [8002DCEC](func_8002DCEC.c) | `ball_predict_path` | Simulates the ball's next 48 frames to know where it will be and on which frame it first touches the ground. |
| [8002E070](func_8002E070.c) | `ball_bounce_damp` | When the forecast ball hits the ground, makes it bounce up softer and slow down, or, if the drop is small, stops the bounce and lets it roll with a little friction. |
| [8002EAC8](func_8002EAC8.c) | `ball_forecast_get` | Tells where the ball will be a given number of frames from now, so players can run to meet it. |
| [8002EB04](func_8002EB04.c) | `ball_trail_reset` | Fills the ball's 48-step memory of past positions with where the ball is now. |
| [8002EB60](func_8002EB60.c) | `ball_hand_holder_clear` | Says that no player is holding or touching the ball with his hands. |
| [8002EB78](func_8002EB78.c) | `ball_hand_holder_set` | Makes a player's hand the ball's anchor: with an even flag the ball stops and is carried in his hand (goalkeeper catch, throw-in), with an odd flag the hand is only watched for touches. |
| [8002EBB4](func_8002EBB4.c) | `ball_hand_holder_clear_if` | Lets go of the ball from a player's hand, but only if he is the one holding it (used when he throws, kicks or loses it). |
| [8002EBDC](func_8002EBDC.c) | `ball_foot_holder_set` | Makes a player's foot the ball's tracked point: with an odd flag it only watches for the ball touching the foot (sliding tackle, goalkeeper dive), with an even flag the ball would be stuck to the foot. (name and description are a best reading, not yet confirmed) |
| [8002EC18](func_8002EC18.c) | `tackle_foot_mark_clear_if` | When a tackle ends, stops tracking this player's tackling leg as the point that can touch the ball (only if he is the one being tracked). |
| [80030324](func_80030324.c) | `dribble_push_ball_ahead` | Taps the ball (only if the player has it) so it rolls to a spot a set distance ahead of where the player will be after a few frames, so he meets it again while dribbling. |
| [80030434](func_80030434.c) | `dribble_push_ball_ahead_dir` | Like dribble_push_ball_ahead but for a direction the player is not facing yet: taps the ball there without turning him and gives back the spot it will reach. |
| [80030580](func_80030580.c) | `dribble_keep_ball_at_feet` | While dribbling, keeps the ball glued just in front of the player in the direction he runs; if the ball has drifted to the side he turns toward it instead. |
| [8004685C](func_8004685C.c) | `ball_in_own_penalty_area` | Tells whether the ball is inside the penalty area a player's team defends (a margin makes the area smaller); used by the goalkeeper and by the special-move lookup. |
| [80049FCC](func_80049FCC.c) | `special23_barrier_repel` | Special move kind 23 (teams 9 and 14): for about 3 seconds a barrier rises at the player's spot; a ball carrier who runs into it is knocked down and the ball bounces back off it. |
| [8004A448](func_8004A448.c) | `special26_wind` | Special move kind 26 (teams 17, 23, 28): for about 11.5 seconds a wind pushes every high ball along the length of the pitch, stronger when the ball is higher. (name and description are a best reading, not yet confirmed) |
| [8004CC2C](func_8004CC2C.c) | `ball_stop_if_owner` | If the player has the ball, stops it dead (keeping its direction) so he can hold it still. |
| [8004CC7C](func_8004CC7C.c) | `ball_push_if_owner` | If the player has the ball, sends it in a new direction with a new speed and slowdown (a dribbling touch); also how a special-move runner retakes the ball. |
| [8004CCD8](func_8004CCD8.c) | `ball_push_keep_dir_if_owner` | If the player has the ball, changes how fast it rolls and slows but keeps its direction (a dribbling touch). |
| [8004CD24](func_8004CD24.c) | `ball_set_lift` | Gives the ball new up-and-down motion while keeping its direction and ground speed; used when it bounces. |
| [8004CD60](func_8004CD60.c) | `ball_stick_to_feet` | If the player has the ball, places it just in front of his feet and makes it move with him. |
| [8004CE14](func_8004CE14.c) | `ball_stick_to_feet_facing` | If the player has the ball, keeps it at his feet moving at his own speed in the way he is facing (carrying the ball). (name and description are a best reading, not yet confirmed) |
| [8004D0C8](func_8004D0C8.c) | `ball_deflect_off_player` | The ball bounces off a player (a block or a parry) and becomes free; it flies off much harder if that player's team has special kind 0x15 running. |
| [8004D85C](func_8004D85C.c) | `ball_give_at_saved_spot_unused` | Unused leftover: would put the still ball on a saved spot and hand it to a player; nothing in the game calls it. |
| [8004EF9C](func_8004EF9C.c) | `ball_touch_record` | Remembers who touched the ball last, where, with which foot or head, and his team's active special shot (keeping the touch before), which later gives the goal caption its scorer, assist, shot distance and special-shot name. |
| [80051128](func_80051128.c) | `ball_push_down_if_owner` | If this player now has the ball, kills its bounce and pulls it down so it settles at his feet (part of trapping it). |
| [8005D034](func_8005D034.c) | `bounce_shot_fx_stop` | When the bouncing special shot (kind 6) has used its last bounce, tells its effect to stop the bounce bursts. |
| [80079BD8](func_80079BD8.c) | `ball_object_reset` | Puts the ball object back to a clean state: on the pitch at the centre spot, not moving or spinning, with its normal gravity and bounce. |
| [80079E00](func_80079E00.c) | `ball_start_still` | Leaves the ball where it is, stopped dead (cases 0-3) or just dropped, and starts the ball's own movement job; used when the ball is placed for a restart or held by a special link. (name and description are a best reading, not yet confirmed) |
| [80079EA0](func_80079EA0.c) | `ball_kick_preset` | Kicks the ball in a direction at one of three fixed strengths (soft, very hard, medium) with the kick sound, for scripted kicks. (name and description are a best reading, not yet confirmed) |
| [80079F84](func_80079F84.c) | `ball_launch_start` | Sends the ball off with a given direction, speed, slowdown, lift and gravity and starts the ball's movement job; used for knocks, stops, pushes and pop-aways. |
| [8007A030](func_8007A030.c) | `ball_relaunch` | Changes the flying ball's direction, speed, slowdown, lift and gravity without restarting its movement job (used for bounces and deflections). |
| [8007A084](func_8007A084.c) | `shot_direction_get` | Gives the direction a player shoots: his stick direction (or the computer's aim) turned into a spot in the goal mouth, or the raw direction when asked. (name and description are a best reading, not yet confirmed) |
| [8007A1BC](func_8007A1BC.c) | `shot_direction_recheck` | Works out the shot direction again at the moment of the kick, from the stick direction remembered earlier (or the player's facing), aimed at the goal mouth. (name and description are a best reading, not yet confirmed) |
| [8007A21C](func_8007A21C.c) | `shot_top_level_speed_bonus` | At the very top shot level (7) adds a random extra to the shot speed; in practice it never fires, because the build-up counter cannot reach that level. (name and description are a best reading, not yet confirmed) |
| [8007A478](func_8007A478.c) | `ball_set_kicker` | Records on the ball who kicked it and which kind of kick it was. |
| [8007A490](func_8007A490.c) | `ball_shot_to_goal_centre` | Fires a shot at the middle of the goal the kicker attacks: a normal shot whose lift depends on the distance to the goal and to the goalkeeper, a flat ground shot, or a slower rising shot, and counts it in the shot statistics. |
| [8007A748](func_8007A748.c) | `special_shot_f01_lob` | Fires the special shot of family 1: a high lob towards the goal the kicker attacks, longer the farther away he is. (name and description are a best reading, not yet confirmed) |
| [8007A8A0](func_8007A8A0.c) | `special_shot_curve` | Fires the curling shot (special shot kinds 2 and 18, and the volley of a ball in the air): the ball flies to the goal in an arc that bends sideways by the amount given, with gentle lift. |
| [8007AA78](func_8007AA78.c) | `special_shot_f07_drive` | Fires the special shot of family 7: a very fast flat drive at the goal along the given direction, with no lift and no gravity. (name and description are a best reading, not yet confirmed) |
| [8007AB80](func_8007AB80.c) | `special_shot_f06_bounce` | Fires the special shot of family 6 at the middle of the goal: a fairly slow, high, heavy ball that bounces several times on its way in. (name and description are a best reading, not yet confirmed) |
| [8007AC64](func_8007AC64.c) | `special_shot_f1D_straight` | Fires the special shot of family 0x1D: a very fast dead-straight ball at the middle of the goal, with no arc and no gravity. (name and description are a best reading, not yet confirmed) |
| [8007AD48](func_8007AD48.c) | `ball_shoot_with_stats` | Shoots the ball in a given direction with speed and lift set by his team's build-up counter and his shooting power, plus his personal curve. |
| [8007B2F0](func_8007B2F0.c) | `ball_kick_curl_soft` | Kicks the ball (a pass, not a shot) with one of 8 strengths from the charge bar, high and slowish, bending with the kicker's curve and steered by the stick afterwards. (name and description are a best reading, not yet confirmed) |
| [8007B3FC](func_8007B3FC.c) | `special_shot_f11_launch` | Fires the special shot of family 0x11: the ball sets off sideways towards a point far ahead and is then flown by its own special motion routine. (name and description are a best reading, not yet confirmed) |
| [8007B694](func_8007B694.c) | `ball_move_frame` | Moves the ball for one frame, turns its spinning look by its speed and counts down the just-shot timer, then waits for the next frame. |
| [8007B778](func_8007B778.c) | `kick_target_in_box_pick` | When a long kick or knock-on is played without a direction, chooses where it goes: a team-mate standing in front of the opposing goal (the nearest for a weak kick, the farthest for a strong one), else the goal mouth, with a little random spread. (name and description are a best reading, not yet confirmed) |
| [8007BAB8](func_8007BAB8.c) | `ball_kick_to_point_marked` | Kicks the ball in a quiet arc to a spot on the pitch and marks it with a special kind, for special passes to a team-mate. (name and description are a best reading, not yet confirmed) |
| [8007BB14](func_8007BB14.c) | `ball_kick_to_point` | Kicks the ball in an arc so it lands on a given spot on the pitch at a given height, optionally without the kick sound. |
| [8007BF9C](func_8007BF9C.c) | `ball_kick_long_plain` | Kicks the ball (a pass/clearance, not a shot) with one of 8 strengths from the charge bar, long and high, with no curve. (name and description are a best reading, not yet confirmed) |
| [8007C048](func_8007C048.c) | `ball_shoot_power_curve_a` | Shoots the ball with one of 8 power levels from the charge bar, adds the shooter's own bend and arms the after-touch so the player can still curve it with the d-pad. (name and description are a best reading, not yet confirmed) |
| [8007C2C4](func_8007C2C4.c) | `ball_dir_to_lead_point` | Gives the direction from the ball to the spot just ahead of a running team-mate, so a player can turn that way before passing to him. |
| [8007C2E8](func_8007C2E8.c) | `ball_pass_to_player` | Kicks a normal pass to a team-mate, aimed at the spot ahead of him where he will be when the ball arrives, and returns the direction it went. |
| [8007C51C](func_8007C51C.c) | `special_pass_12_launch` | Fires the special move "kind 0x12": a fast, flat, almost weightless ball sent ahead of a chosen team-mate toward the goal he attacks. |
| [8007C5A4](func_8007C5A4.c) | `ball_dir_to_lead_point_b` | Gives the direction from the ball to the spot ahead of a team-mate using the second (set-piece / goalkeeper) pass style, so the kicker can face that way first. |
| [8007C5C8](func_8007C5C8.c) | `ball_pass_to_player_b` | Kicks a pass to a team-mate in the second style (a slightly higher arc, used at set pieces and by the goalkeeper), with or without the kick sound. |
| [8007C644](func_8007C644.c) | `ball_kick_ground_a` | Kicks the ball low along the ground in a direction, with one of 8 strengths (only strengths 0 and 4 are used by the game). |
| [8007C6F8](func_8007C6F8.c) | `ball_kick_dir_fixed` | Hits a loose ball first time into space with one fixed strength and a small lift, when the alternative pass style has no team-mate to go to. |
| [8007C774](func_8007C774.c) | `ball_kick_ground_b` | Kicks the ball low along the ground in a direction with one of 8 strengths from a second, flatter strength table (the game uses only the weakest). |
| [8007C820](func_8007C820.c) | `ball_deflect_half_speed` | Makes the ball glance off a player in a new direction at half its speed and flat, for deflections where the ball just brushes him. |
| [8007C89C](func_8007C89C.c) | `ball_knock_away` | Makes the ball bounce off a player who blocks or parries it, at a set speed with a little lift (much harder when his team's special 0x15 is on). |
| [8007C91C](func_8007C91C.c) | `ball_parry_launch` | Sends the ball off in a given direction, strength (halved) and lift; used when the goalkeeper punches or fumbles a shot away. |
| [8007C9B0](func_8007C9B0.c) | `ball_reset_start_task` | Puts the ball back to a clean resting state and starts its own every-frame job, at match start and when the ball is put back on a remembered spot. (name and description are a best reading, not yet confirmed) |
| [8007C9E0](func_8007C9E0.c) | `kick_direction_from_input` | Reads which way a kick should go: the d-pad direction (turned to match the camera) for a human player, or the computer player's chosen aim. |
| [8007CA80](func_8007CA80.c) | `ball_kick_reset` | Wipes the ball's previous kick (spin, kicker, special-shot kind, after-touch) just before every new kick or release. |
| [8007CACC](func_8007CACC.c) | `ball_drop_reset` | Stops the ball where it is with no speed and a gentle fall, when a player lets it drop instead of placing it dead. |
| [8007CAEC](func_8007CAEC.c) | `special_shot_on_bounce` | When a kicked ball hits the ground, ends a special shot's effect (or, for the bouncing shot kind 6, counts its bounces) and restores normal gravity for shots that flew without it. |
| [8007D260](func_8007D260.c) | `lead_distance_by_speed` | Scales how far ahead of a team-mate a pass is aimed by how fast that team-mate is running (faster runner, longer lead). |
| [8007D448](func_8007D448.c) | `ball_aim_to_lead_point` | Gives the direction from the ball to the spot ahead of a team-mate where a pass should meet him (without kicking). |
| [8007D8F8](func_8007D8F8.c) | `special_pass_12_ball_aim_unused` | Would aim the special pass of kind 18 straight up the pitch ahead of a team-mate and set its speed and flight; an unused, slightly faster twin of special_pass_12_ball_aim that the shipped game never calls. |
| [8007DB04](func_8007DB04.c) | `special_pass_12_ball_aim` | For the special pass of kind 18 (Brazil, Japan, Yugoslavia), picks the spot ahead of the receiving team-mate in the direction his team attacks, clamps it inside the pitch, and sets the ball's direction, speed and arrival time so it flies fast and flat to meet him. |
| [8007DD14](func_8007DD14.c) | `ball_set_speed_lift_dist` | Sets the ball's speed for a given distance and the upward push it needs to land at its target height. |
| [8007DDC0](func_8007DDC0.c) | `ball_set_speed_lift_scaled` | Sets a normal pass's lift and speed so the ball reaches the team-mate's lead spot in the planned flight time, using pass calibration factors. |
| [8007DE50](func_8007DE50.c) | `ball_set_lift_for_target` | Works out how long the ball will fly to its target and the upward push needed to arrive at the target height. |
| [8007DF04](func_8007DF04.c) | `ball_aim_at_target` | Points the ball at its target spot and works out the distance and flight time. |
| [8007E170](func_8007E170.c) | `ball_set_lift_fraction` | Sets the ball's upward push for only part of its flight time while still landing at the target height; nothing in the game calls it (leftover). (name and description are a best reading, not yet confirmed) |
| [8007E340](func_8007E340.c) | `shot_aftertouch_bend` | After a curling shot, lets the shooter bend the ball once, left or right, by pushing the d-pad away from where it pointed at the kick, for half the flight. (name and description are a best reading, not yet confirmed) |
| [8007E46C](func_8007E46C.c) | `ball_bounce_sideways` | Bounces the ball off a goal surface that runs along the pitch (post side or side netting) and tells the special shot it hit the goal. |
| [8007E4AC](func_8007E4AC.c) | `ball_mirror_heading_quiet` | Turns the ball back sideways (mirrored direction) without any hit effect, used to keep it inside the goal. |
| [8007E4CC](func_8007E4CC.c) | `ball_bounce_lengthways` | Bounces the ball back off a goal surface facing the pitch (front of a post or back of the net) and tells the special shot it hit the goal. |
| [8007E50C](func_8007E50C.c) | `ball_bounce_vertical` | Bounces the ball down or up when it hits the crossbar or the roof of the net, and tells the special shot it hit the goal. |
| [8007E540](func_8007E540.c) | `ball_slow_down` | Takes speed off the ball when it hits the goal frame or net (half, or about two thirds if a special shot is still going), never below a minimum. |
| [8007E578](func_8007E578.c) | `ball_scale_lift` | Weakens (or strengthens) the ball's up-down speed by a factor, keeping its direction, after a hit. |
| [8007E5C4](func_8007E5C4.c) | `ball_in_net_task` | The ball's every-frame job while it is inside the net: it keeps moving and colliding but stops its rolling animation. |
| [8007ED78](func_8007ED78.c) | `object_flight_step` | Moves a flying object (the ball) one frame: along its heading with curve, up and down with gravity, bouncing on the ground. |
| [8007EE58](func_8007EE58.c) | `goal_net_init` | At match start, finds the 18 movable points of the goal-net model and remembers their resting positions so the net can bulge and spring back. |
| [8007EF40](func_8007EF40.c) | `goal_net_reset` | Puts the 18 movable points of the goal net back in their resting place, so the net looks untouched again. |
| [8007EFA8](func_8007EFA8.c) | `ball_enter_net` | When the ball crosses the goal line into the net, caps its speed and switches it to the in-the-net motion so the net catches it. |
| [8007F020](func_8007F020.c) | `goal_net_mix_left_2_3` | Helper for bulging the goal net: the point two thirds of the way from the net's -488 edge to the given spot. |
| [8007F064](func_8007F064.c) | `goal_net_mix_left_1_3` | Helper for bulging the goal net: the point one third of the way from the net's -488 edge to the given spot. |
| [8007F0A8](func_8007F0A8.c) | `net_mid_to_right` | Helper for bulging the goal net: the point halfway between a value and the net's +488 edge. |
| [8007F0D0](func_8007F0D0.c) | `net_mid_to_left` | Helper for bending the goal net when the ball hits its middle column: puts the neighbouring net point halfway between the hit spot and the left side net. |
| [8007F0F4](func_8007F0F4.c) | `goal_net_mix_right_1_3` | Helper for bending the goal net when the ball hits near one side: puts a net point one third of the way from the right side net toward the hit spot. |
| [8007F13C](func_8007F13C.c) | `goal_net_mix_right_2_3` | Helper for bending the goal net when the ball hits near one side: puts a net point two thirds of the way from the right side net toward the hit spot. |
| [8007F184](func_8007F184.c) | `goal_net_scale_2_3` | Helper for bending the goal net when the ball hits the top row: the net point below sits at two thirds of the hit height. |
| [8007F1B0](func_8007F1B0.c) | `goal_net_scale_1_3` | Helper for bending the goal net when the ball hits the top row: the lowest net point sits at one third of the hit height. |
| [8007F1DC](func_8007F1DC.c) | `goal_net_mid_to_top` | Helper for bending the goal net when the ball hits the middle row: puts the top net point halfway between the hit spot and the top of the net. |
| [8007F1F4](func_8007F1F4.c) | `goal_net_mid_to_ground` | Helper for bending the goal net when the ball hits the middle row: puts the bottom net point halfway between the hit spot and the ground. |
| [8007F200](func_8007F200.c) | `goal_net_two_thirds_to_top` | Helper for bending the goal net when the ball hits the bottom row: puts the top net point about two thirds of the way up from the hit spot to the top of the net. |
| [8007F248](func_8007F248.c) | `goal_net_one_third_to_top` | Helper for bending the goal net when the ball hits the bottom row: puts the middle net point one third of the way up from the hit spot to the top of the net. |
| [8007F28C](func_8007F28C.c) | `net_two_thirds_from_back` | Helper for bending the goal net: how far the net points next to the hit spot bulge out, two thirds of the push past the back of the net. |
| [8007F2C8](func_8007F2C8.c) | `net_one_third_from_back` | Helper for bending the goal net: how far the farther net points bulge out, one third of the push past the back of the net. |
| [8007F96C](func_8007F96C.c) | `ball_mirror_heading_back` | Bounces the ball off the back of the net by turning its direction front-to-back (it now rolls back out toward the goal mouth). |
| [8007F988](func_8007F988.c) | `ball_keep_inside_net` | Keeps a ball that is inside the goal between the two side nets, bouncing it back sideways if it touches one. |
| [8007FC3C](func_8007FC3C.c) | `ball_is_in_net` | Tells whether the ball is currently in the goal net. |
| [8007FC4C](func_8007FC4C.c) | `goal_net_replay_set` | During a replay, shapes the goal net for the frame being shown: bent where the ball is if the ball was in the net, otherwise back at rest. |
| [8008BCCC](func_8008BCCC.c) | `goal_net_reset_wrap` | Puts the goal net back at rest (called after goals and restarts). |

## util (68)

| piece | name | what it does |
|---|---|---|
| [80013530](func_80013530.c) | `empty_stub_after_screen_mode` | An empty routine that does nothing; a leftover sitting right after the screen-mode setup and never used by the game. |
| [800137A0](func_800137A0.c) | `heap_reset` | Resets the free-memory area: from the end of the game program up to 0x801F5400. |
| [800137DC](func_800137DC.c) | `heap_alloc` | Takes a block of the free memory (rounded to 4 bytes) and stops the game if there isn't enough. |
| [800141AC](func_800141AC.c) | `vblank_tick` | Runs once per TV frame: stirs the random numbers and advances the game's two frame counters (one used for waits, one counted from the start of each match). (name and description are a best reading, not yet confirmed) |
| [800143C0](func_800143C0.c) | `fatal_error` | Stops the game with an error code when something impossible happens (out of memory, bad file). |
| [80014510](func_80014510.c) | `task_setup` | Fills one task slot with the routine to run, marks it ready and gives it its own stack. |
| [80014550](func_80014550.c) | `task_start` | Starts a routine as a background task in the given slot (43 places use it). |
| [80014590](func_80014590.c) | `task_start_arg1` | Starts a background task and hands it one value to work with. |
| [800145E4](func_800145E4.c) | `task_start_arg2` | Starts a background task and hands it two values to work with. |
| [800146B0](func_800146B0.c) | `task_start_arg4` | Starts a background task and hands it four values to work with. |
| [80014728](func_80014728.c) | `task_resume` | Lets a paused task run again. |
| [80014758](func_80014758.c) | `task_pause` | Freezes a task until it is resumed (used to pause the match). |
| [800147A8](func_800147A8.c) | `task_kill` | Stops a task for good by emptying its slot. |
| [800147C0](func_800147C0.c) | `task_is_active` | Tells whether a task slot is still busy (running or sleeping). |
| [80014804](func_80014804.c) | `task_kill_all` | Stops every one of the 40 background tasks at once. |
| [80015AF4](func_80015AF4.c) | `task_idle_forever` | A background job that does nothing, just sleeping one frame at a time forever. |
| [80017F98](func_80017F98.c) | `mem_alloc_or_warn_7f98` | Asks for a cleared block of memory and prints a warning if there is none (same piece as L80017F98). |
| [8001A4BC](func_8001A4BC.c) | `stub_return_zero` | Does nothing and always answers 0 (a left-over check called from many player moves). |
| [8002008C](func_8002008C.c) | `object_screen_pos_get` | Gives where an object is on the screen (x, y, depth); the special-shot effects use it to place their effects on the ball. |
| [800200AC](func_800200AC.c) | `object_get_pos` | Gives the position (x, y, height) of a player or the ball. |
| [80024A50](func_80024A50.c) | `objects_count_and_clear_unused` | Would count how many of four match objects (every second one from a start number) are active and then switch off eight objects from another start number; left-over code the shipped game never calls, real purpose unknown. (name and description are a best reading, not yet confirmed) |
| [80026B70](func_80026B70.c) | `point_box_region` | Tells where a point lies compared with a rectangle: 0 inside, or 1 to 8 for the eight areas around it (behind, in front, to the sides, corners). |
| [80026BC8](func_80026BC8.c) | `point_quadrant_bits` | Compares two points and says on which side of each other they are, as two yes/no bits. |
| [80028D1C](func_80028D1C.c) | `read_be32_add` | Reads a 4-byte big-endian number from packed data and adds an offset (used to find formation data). |
| [8002EC40](func_8002EC40.c) | `sort_ids_by_value` | Puts a list of numbers (e.g. players) in order from the smallest to the largest of their matching values. |
| [8003402C](func_8003402C.c) | `angle_gap_band` | Sorts the gap between two directions into 4 bands: almost straight, slight, wide, behind (the glued func_80034098 does the same for distances). |
| [8003C058](func_8003C058.c) | `heading_turn_limited` | Turns a direction slowly toward a wanted direction, or says no if the wanted direction is outside the allowed range. |
| [8004407C](func_8004407C.c) | `percent_scale_u8` | Scales a 0-255 value by a percentage (e.g. 150 = one and a half times), capped at 255. |
| [8004B55C](func_8004B55C.c) | `obj_dist2_to_target` | Gives the squared distance from an object to the spot it is heading for. |
| [8004B598](func_8004B598.c) | `angle_from_anchor` | Gives the direction from a player's reference point to where he stands now. |
| [8004B5D0](func_8004B5D0.c) | `angle_from_point` | Gives the direction from a point on the pitch to an object. |
| [8004B600](func_8004B600.c) | `obj_dist2_to_point` | Measures how far a player or the ball is from a spot on the pitch (squared, for quick comparisons). |
| [8004B634](func_8004B634.c) | `obj_dist_to_point` | Gives the distance from an object to a point on the pitch. |
| [8004B680](func_8004B680.c) | `point_at_angle_from_obj` | Works out the spot at a given distance from a player in a given direction (e.g. where the ball sits in front of his feet). |
| [8004B708](func_8004B708.c) | `angle_between_objects` | Gives the direction from one match object (player or ball) to another. |
| [8004B758](func_8004B758.c) | `dist2_between_objects` | Measures how far apart two match objects are (squared). |
| [8004B834](func_8004B834.c) | `angle_from_attacked_goal` | Gives the direction from the goal a player's team is attacking to an object, so moves and shots can be aimed at that goal. |
| [8004C9E4](func_8004C9E4.c) | `angle_turn_toward` | Turns a direction toward a target by at most a given step. |
| [8004CA70](func_8004CA70.c) | `angle_midpoint` | Gives the direction halfway between two directions. |
| [8004CB38](func_8004CB38.c) | `angle_diff` | Tells how far apart two directions are (0 to half a turn). |
| [8004CB70](func_8004CB70.c) | `angle_sub_signed` | Gives the signed difference between two directions (which way to turn). |
| [8004CE6C](func_8004CE6C.c) | `point_behind_obj` | Works out a pitch point at a given distance from an object in a given direction. |
| [8004D7DC](func_8004D7DC.c) | `start_speed_for_distance` | Works out the starting speed needed to cover a distance in N frames while slowing down by a set amount each frame (for timed ball touches). |
| [800514B0](func_800514B0.c) | `fx_wait_one_frame` | Waits one frame (small helper used by the special-shot effects). |
| [8005982C](func_8005982C.c) | `fx_timer_tick` | Moves an effect's frame counter forward by one, unless the effect is frozen. |
| [8005986C](func_8005986C.c) | `fx_timer_untick` | Moves an effect's frame counter back by one, unless the effect is frozen. |
| [8005A05C](func_8005A05C.c) | `line_from_points_unused` | Works out the straight line passing through two points; only used by a helper the game never calls. |
| [8005A09C](func_8005A09C.c) | `line_cross_segment_unused` | Checks whether two points lie on opposite sides of a line and if so finds the crossing point; leftover code the shipped game never calls. |
| [8005A164](func_8005A164.c) | `line_intersect_unused` | Finds the point where two straight lines meet; only used by a helper the game never calls. |
| [80074E3C](func_80074E3C.c) | `mem_zero` | Fills a block of memory with zeros, a word at a time when it can; a general helper that the finished game never calls. |
| [80074EE0](func_80074EE0.c) | `mem_compare_n_unused` | Checks whether two texts are the same for up to a given number of letters, stopping at the end of the first one (0 = same, -1 = different); a general helper that the finished game never calls. |
| [80074F28](func_80074F28.c) | `rand_seed` | Puts the random-number generator in its fixed starting state at power-on. |
| [80074F7C](func_80074F7C.c) | `rand_stir` | Stirs the random-number generator once every TV frame, so random events depend on timing. |
| [80074FF8](func_80074FF8.c) | `rand_byte` | Gives a random number from 0 to 255. |
| [80075088](func_80075088.c) | `rand16` | Gives a random 16-bit number (the game's main dice). |
| [80075118](func_80075118.c) | `rand_below` | Gives a random number from 0 up to (not including) n. |
| [8007514C](func_8007514C.c) | `read_be32` | Reads a 4-byte number stored in big-endian order (as in some data files). |
| [800751B0](func_800751B0.c) | `read_be12` | Reads a 12-bit number stored high byte first in two bytes, used to read angles and values from camera and match-scene scripts. |
| [80075964](func_80075964.c) | `int_to_bcd` | Turns a number into the digit-by-digit form used to print it (up to 8 digits, keeps the sign). |
| [800759E8](func_800759E8.c) | `bcd_to_int` | Turns a number stored digit-by-digit (up to 8 digits) back into an ordinary number. |
| [80075B6C](func_80075B6C.c) | `segments_intersect` | Tells whether two line segments cross each other. |
| [80075C38](func_80075C38.c) | `segment_crosses_line` | Tells whether two points lie on opposite sides of a line (or one sits on it); half of the test that two paths cross, used by a special-shot routine. |
| [80075CEC](func_80075CEC.c) | `point_side_of_line` | Tells on which side of a line a point lies (left, right, or exactly on it). |
| [8008BC34](func_8008BC34.c) | `stub_8008BC34` | Does nothing (empty placeholder left in the game). |
| [8008BC3C](func_8008BC3C.c) | `stub_8008BC3C` | Does nothing (empty placeholder left in the game). |
| [8008CB40](func_8008CB40.c) | `wait_frames` | Waits a number of TV frames, letting other tasks run meanwhile (or just waiting for the screen if no task is active). |
| [800947E8](func_800947E8.c) | `color_to_vector` | Turns a red/green/blue colour into a fixed-point number triple (x4096). |
| [80095DB0](func_80095DB0.c) | `value_step_to_target` | Moves a value by its speed each call and, if asked, stops exactly on the target when it is reached or passed. |

## input (45)

| piece | name | what it does |
|---|---|---|
| [80013538](func_80013538.c) | `soft_reset_combo_check` | Watches for the reset combination (hold Select, then press Start and hold both about 2 seconds) and says when to go back to the start of the game. (name and description are a best reading, not yet confirmed) |
| [80013950](func_80013950.c) | `pad_init` | Starts up both controllers at boot (clears their buffers, turns on vibration where present, starts reading them). |
| [80013AF4](func_80013AF4.c) | `pad_reset_all` | Forgets every button state of both controllers, so buttons held during an action replay do not leak into the match when it resumes. |
| [80013B70](func_80013B70.c) | `pad_clear_history` | Clears the 32-frame button history of one controller, which the game uses to auto-repeat a held button in menus. |
| [80013BB4](func_80013BB4.c) | `pad_vibration_update` | Every frame updates the rumble of both controllers: counts down the short buzz and the strong shake started by tackles and hard knocks, and sends them to the pad only if vibration is ON in the Options. |
| [80014154](func_80014154.c) | `pad_vibration_available` | Tells whether at least one plugged-in controller can vibrate; if none can, the Options screen forces the vibration setting off. |
| [80026490](func_80026490.c) | `skip_button_pressed` | Tells whether a human player is pressing Start or Cross to skip a banner, a goal caption or a replay, using the right controller for the game mode. |
| [8002CCF8](func_8002CCF8.c) | `pause_requested` | Tells whether a human player pressed Start (or pulled out his controller) to pause the match, and remembers whose controller will drive the pause menu. |
| [8002D594](func_8002D594.c) | `replay_scrub_input` | Left-over code never used by the game: would let a player wind a replay forward with Right or back with Left on the d-pad, one frame at a time while holding Cross. |
| [8003BF44](func_8003BF44.c) | `pad_steer_aim` | While the player holds the direction pad, slowly turns his aim toward it (within a limit). |
| [8003E630](func_8003E630.c) | `human_onball_input` | Reads the human player's controller while he has the ball: turns him smoothly toward the d-pad direction, notes when he wants to sprint, and starts a shot, pass, charged kick or special shot when the matching button is pressed. |
| [8003F068](func_8003F068.c) | `pad_read_onball_command` | Reads what the human player asks while he has the ball: a special shot (L1 + triangle/square/cross for his 3 special shots) or one of the three action buttons: shoot, pass, charged kick. |
| [8003F19C](func_8003F19C.c) | `pad_read_loose_ball_command` | Reads what the human player asks when nobody has the ball: a special move allowed on a loose ball (L1 + triangle/square/cross, his slots 3-5) or one of the three action buttons for a first-time kick. |
| [8003F88C](func_8003F88C.c) | `shot_power_charge` | When the human presses the charged-kick button with the ball, starts the kick and raises its power while the button is held (8 power levels). |
| [8004B7AC](func_8004B7AC.c) | `pad_direction_world` | Tells which way a controller's d-pad points on the pitch (taking the camera turn into account), or none. |
| [8004B7E8](func_8004B7E8.c) | `pad_direction_or_facing` | Gives the direction a player's controller is pushing (turned by the camera), or the way the player is facing if nothing is pressed; used to aim first-time passes and goalkeeper kicks. |
| [8005141C](func_8005141C.c) | `player_wanted_heading` | Gives the direction a player wants to face: the controller's direction if a human drives him, otherwise his own planned direction. |
| [80072004](func_80072004.c) | `control_setup_kickoff` | Before a kick-off, makes sure each team's selected player is the right one and wired to its controller, and switches the automatic player-switching off until play starts. |
| [80072174](func_80072174.c) | `control_switch_tasks_start` | Starts the helpers that keep choosing which player each team's controller (or the computer) moves, once play is live. |
| [8007219C](func_8007219C.c) | `control_switch_task_team0` | Starts (or restarts) team 0's background helper that keeps picking the player it controls: human rules when a pad drives the team, computer rules otherwise. |
| [800721C4](func_800721C4.c) | `control_switch_task_team1` | Starts (or restarts) team 1's background helper that keeps picking the player it controls: human rules when a pad drives the team, computer rules otherwise. |
| [800721EC](func_800721EC.c) | `control_switch_on_knockdown` | When the outfield player a team is moving gets knocked down, restarts that team's switching helper so control jumps to another player. |
| [8007243C](func_8007243C.c) | `control_request_switch_to` | Asks a team's switching helper to move control to a player who has just blocked or deflected the ball. |
| [800734D4](func_800734D4.c) | `player_selectable` | Tells whether a player can be taken under control (on the pitch and not busy with a locked action). |
| [800739C0](func_800739C0.c) | `player_nearest_landing_selectable` | Finds the team's selectable player closest to where a kicked ball will come down (or where the carrier will be in 15 frames), so control goes to the one who can reach it. |
| [80073A7C](func_80073A7C.c) | `controlled_auto_team0` | Gives control of team 0 to its selectable player closest to the ball. |
| [80073AA8](func_80073AA8.c) | `controlled_auto_team1` | Gives control of team 1 to its selectable player closest to the ball. |
| [80073AD4](func_80073AD4.c) | `player_nearest_ball_selectable` | Finds the team's selectable player closest to where the ball is about to be (a few frames ahead), or nobody. |
| [80073B94](func_80073B94.c) | `controlled_set_team0` | Makes a team-0 player the one its controller moves and gives him the behaviour for the restart he is taking (kick-off, free kick, corner...). |
| [80073BF4](func_80073BF4.c) | `controlled_set_team1` | Makes a team-1 player the one its controller moves and gives him the behaviour for the restart he is taking. |
| [80073C7C](func_80073C7C.c) | `control_mark_team0` | While play is live, turns a team-0 player into the human-driven player and wires him to his controller. |
| [80073CE8](func_80073CE8.c) | `control_mark_team1` | While play is live, turns a team-1 player into the human-driven player and wires him to his controller. |
| [80073DAC](func_80073DAC.c) | `control_release_team0` | Gives a team-0 player back to the computer: goalkeeper behaviour for player 0, normal behaviour otherwise. |
| [80073E04](func_80073E04.c) | `control_release_team1` | Gives a team-1 player back to the computer: goalkeeper behaviour for player 11, normal behaviour otherwise. |
| [80073E60](func_80073E60.c) | `control_give_team0` | Switches the human's control on team 0 from the current player to another one. |
| [80073EA4](func_80073EA4.c) | `control_give_team1` | Switches the human's control on team 1 from the current player to another one. |
| [8007425C](func_8007425C.c) | `control_mark_both` | Marks the currently controlled player of each team as human-driven and wires him to his controller. |
| [8007436C](func_8007436C.c) | `control_resume_with_keepers` | Turns human control back on: everyone else to the computer, both goalkeepers in keeper mode, controlled players re-marked. |
| [800743AC](func_800743AC.c) | `control_resume` | Unused leftover: would turn human control back on like control_resume_with_keepers but without resetting the goalkeepers. |
| [80074660](func_80074660.c) | `control_to_pass_receiver_team0` | After a team-0 player passes, hands the controller from the passer to the team-mate receiving the ball. |
| [80074698](func_80074698.c) | `control_to_pass_receiver_team1` | After a team-1 player passes, hands the controller from the passer to the team-mate receiving the ball. |
| [80077188](func_80077188.c) | `controls_turn_set` | Sets how much the controller directions are turned so that up/down/left/right on the pad match what the camera shows during set pieces. |
| [800804BC](func_800804BC.c) | `kick_power_hold_frame` | For one frame, if a human controls this player and is still holding the button of the kick he chose, adds one to the kick's power; then waits a frame. |
| [8008A2F4](func_8008A2F4.c) | `menu_cursor_updown` | Moves a menu choice up or down with the d-pad, wrapping around, with a click sound if asked. |
| [8008A430](func_8008A430.c) | `menu_cursor_leftright` | Moves a menu value left or right with the d-pad, wrapping around, with a click sound if asked. |

## menu (43)

| piece | name | what it does |
|---|---|---|
| [80014348](func_80014348.c) | `player_team_set_from_home` | Makes the home team the player's team (team number capped at 31). |
| [80015B0C](func_80015B0C.c) | `cursor_set_row` | Moves the menu cursor next to one of the three choices (play the match, save to memory card, quit) on the cup and league screens. (name and description are a best reading, not yet confirmed) |
| [80015ED8](func_80015ED8.c) | `standings_player_row_blink` | Makes the player's own line in the group or league table blink (off for half of every 16 frames) and then stay lit from frame 80, so you can spot your team. |
| [80016424](func_80016424.c) | `tournament_load_bracket` | Copies the knockout lists of every round played so far (16, 8, 4, 2 teams) into the bracket screen so it can draw who went through. |
| [80016560](func_80016560.c) | `bracket_player_in_lower_half` | Tells whether the player's team is in the second half of the 16-team bracket, so the bracket screen opens on the half that holds his team. |
| [80016828](func_80016828.c) | `bracket_markers_close_in` | Animation step of the bracket: slides the markers of the teams that won sideways towards each other, 2 pixels a frame, while the player's marker keeps blinking. |
| [8001691C](func_8001691C.c) | `bracket_markers_move_up` | Animation step of the bracket: lifts the markers of the teams that won up one level, 2 pixels a frame, while the player's marker keeps blinking. |
| [800169E4](func_800169E4.c) | `bracket_find_player` | Finds where the player's team sits in the 16-team bracket and picks its marker to blink, restarting the blink timer. |
| [80016A44](func_80016A44.c) | `bracket_blink_player` | Makes the player's team marker on the bracket blink. |
| [800172CC](func_800172CC.c) | `main_menu_session` | Resets memory and the camera and runs the main menu (Friendly, Cup, League, Knockout, Options) until a mode is chosen and set up. |
| [80017F64](func_80017F64.c) | `group_get` | Gives the record of cup group number n (0-15), or nothing if out of range. |
| [80017FE8](func_80017FE8.c) | `group_find_team` | Finds the cup group a team plays in. |
| [800183B8](func_800183B8.c) | `group_set_result` | Writes a match result into the group table: win 3 points, loss 0, draw 1 each. |
| [80018488](func_80018488.c) | `group_set_result_teams` | Records a result between two teams, finding their group and places first. |
| [80018768](func_80018768.c) | `group_get_result` | Tells how many points team A got against team B (0xFF = not played). |
| [80018900](func_80018900.c) | `groups_init` | Sets up G empty cup groups of T teams each, numbering teams in order and marking every match unplayed. |
| [80018C1C](func_80018C1C.c) | `knockout_opponent` | Finds a team's opponent in the current knockout round (its neighbour in the list). |
| [80088C80](func_80088C80.c) | `pause_menu_run` | Runs the pause menu during a match: Continue, team settings (formation and style), camera, or Quit, moving with the d-pad and choosing with Cross, Start or Triangle closing it. |
| [800892B0](func_800892B0.c) | `pause_quit_confirm` | The 'quit the match?' question in the pause menu: No/Yes with the d-pad, Cross on Yes ends the match and goes back to the menus, Triangle or Cross on No returns to the pause menu. |
| [800894D8](func_800894D8.c) | `prematch_team_setup_screen` | Shows the team setup screen before kick-off where each player can change his team's formation, style and line-up, and waits until both are done. (name and description are a best reading, not yet confirmed) |
| [800895E0](func_800895E0.c) | `result_screen_run` | Shows the score screen at half time and at the end of a match (goals per period and the match statistics), lets the player pick between the goal list and continuing, and returns when he continues. |
| [80089B08](func_80089B08.c) | `result_goal_list_scroll` | On the end-of-match result screen, shows the list of goals and lets the player scroll it up and down until he presses a button to go back. |
| [8008A244](func_8008A244.c) | `result_digit_draw` | Draws one score digit (0-9) at a spot in a goal-list row of the result screen. |
| [8008EA40](func_8008EA40.c) | `options_set_defaults` | Puts all game options back to factory values (both the live set and the copy being edited, volumes at 8). |
| [8008F3B4](func_8008F3B4.c) | `main_menu_run` | Runs the main menu (Friendly, Cup, League, Knockout, Options) with its music until the player has chosen and set up a game mode. |
| [8008F5BC](func_8008F5BC.c) | `cup_menu_new_or_continue` | Menu of the Cup (32 teams, groups then knockout): choose New to pick a team and start, or Continue to load the saved cup from the memory card; Back returns. |
| [8008F768](func_8008F768.c) | `league_menu_new_or_continue` | Menu of the League (8 teams): New to pick a team and start, or Continue from the memory card. |
| [8008F914](func_8008F914.c) | `knockout_menu_new_or_continue` | Menu of the Knockout (16 teams): New to pick a team and start, or Continue from the memory card. |
| [8009018C](func_8009018C.c) | `options_menu_run` | Runs the Options screen and, if the player confirms, makes the new settings live and saves them to the memory card. |
| [80090250](func_80090250.c) | `team_select_home` | The team choice screen: shows the 3x12 grid of teams, keeps the three hidden teams locked until their competition is won and team 35 always locked, and stores the chosen team as the home team. |
| [80090944](func_80090944.c) | `team_grid_icon_place` | Puts a team badge on the team-select grid at a column and row (three blocks of four columns with a gap between blocks). |
| [800909A4](func_800909A4.c) | `team_grid_index` | Turns a cursor position on the team-choice grid into a team number (3 rows, 12 columns grouped in blocks of 4). |
| [800909D0](func_800909D0.c) | `team_grid_cursor_move` | Moves a player's cursor on the 12x3 team-select grid, skipping empty squares and the team the other player already chose. |
| [80090B00](func_80090B00.c) | `team_preview_left_show` | On the team-select screen, shows the information panel of the team under the cursor on the left side: country name and the names of its three special moves. |
| [80090E9C](func_80090E9C.c) | `team_preview_right_show` | On the two-team select screen, shows the information panel of the second player's (right side) team: country name and the names of its three special moves. |
| [80091774](func_80091774.c) | `options_row_change` | On the Options screen, changes the value of the chosen row with left/right (difficulty, match length, day/night, weather, extra time, penalties, vibration, music volume, effects volume) and shows the new value. |
| [80091A44](func_80091A44.c) | `options_label_difficulty` | Shows on the Options screen the chosen difficulty: Very Easy, Easy, Normal, Hard or Very Hard. |
| [80091AF8](func_80091AF8.c) | `options_label_match_length` | Shows on the Options screen the chosen match length: 5, 10, 15 or 20 minutes. |
| [80091BA4](func_80091BA4.c) | `options_label_day_night` | Shows on the Options screen whether friendlies are played by Day or at Night. |
| [80091BFC](func_80091BFC.c) | `options_label_weather` | Shows on the Options screen whether friendlies are played in Clear or Rainy weather. |
| [80091C54](func_80091C54.c) | `options_label_extra_time` | Shows on the Options screen YES or NO for extra time (golden goal) after a drawn friendly. |
| [80091CAC](func_80091CAC.c) | `options_label_penalties` | Shows on the Options screen YES or NO for a penalty shoot-out after a drawn friendly. |
| [80091D04](func_80091D04.c) | `options_label_vibration` | Shows on the Options screen ON or OFF for controller vibration. |

## sound (43)

| piece | name | what it does |
|---|---|---|
| [8005A464](func_8005A464.c) | `special_fx_19_sound` | Plays the team sound of special-shot kind 19 for team 1 or 2 each time the special pass is kicked (sound 1 for the first two variants, sound 3 for the third). |
| [80071C9C](func_80071C9C.c) | `special_sound_script_get` | Gives the sound list of a special-shot effect: which sound plays on which voice and when, by effect number. |
| [80071F1C](func_80071F1C.c) | `fx_sounds_stop_mask` | Stops the special-shot sounds that the effect's sound list started (one bit per voice), for the team that fired. |
| [80071FA0](func_80071FA0.c) | `special_shot_sfx_stop_team` | Silences all 12 special-shot sound effects of one team when its special-shot show ends or is replaced. |
| [8008C660](func_8008C660.c) | `music_queue_pop` | Removes the first request from the CD job's music queue (play, pause, resume or stop) once it has been handled. |
| [8008CFA8](func_8008CFA8.c) | `music_request_play` | Asks the CD job to play a music track from the disc (looping or once), waiting if 15 requests are already queued. |
| [8008D060](func_8008D060.c) | `music_request_pause` | Asks the CD job to pause the music (used when the game is paused). |
| [8008D0D8](func_8008D0D8.c) | `music_request_resume` | When the game is unpaused, asks the CD job to resume the music, or to start the match music if none was playing. |
| [8008D18C](func_8008D18C.c) | `music_request_stop` | Queues a request to stop (pause) the CD music, used when leaving screens, at the end of a match and when pausing. |
| [8008D204](func_8008D204.c) | `cd_music_loop_check` | Called by the CD drive while music plays: when the track runs past its end it jumps back to the start so the music loops (or pauses it if looping is off). |
| [8008D454](func_8008D454.c) | `cd_music_set_volume` | Sets the loudness of the CD music on both speakers. |
| [8008D484](func_8008D484.c) | `music_volume_set_level` | Sets the music volume from the 16-step option (0-15) chosen on the Options screen. |
| [8008D710](func_8008D710.c) | `sound_system_init` | Starts the sound system at power-on and marks every sound bank as not loaded. |
| [8008D780](func_8008D780.c) | `sound_common_banks_load` | Loads the game's three shared sound banks from the disc and starts sound playback with reverb. |
| [8008D89C](func_8008D89C.c) | `sound_set_sfx_volume` | Sets the sound-effects volume level chosen in the options and works out the real loudness from a table. |
| [8008D8C0](func_8008D8C0.c) | `team_sound_banks_load` | Loads the two playing teams' own sound banks (one per team) for the match. |
| [8008D95C](func_8008D95C.c) | `team_sound_banks_free` | Silences all sounds and frees the two teams' sound banks after the match. |
| [8008D9D4](func_8008D9D4.c) | `sound_shutdown` | Stops all music and sounds, closes every loaded sound bank and shuts the sound system down (before another program starts). |
| [8008DB14](func_8008DB14.c) | `ambient_slots_clear` | Empties the 8 slots that track long-running background sounds (crowd and the like). |
| [8008DB48](func_8008DB48.c) | `sfx_slots_clear` | Empties the two sets of 12 slots that track short sound effects. |
| [8008DB98](func_8008DB98.c) | `sound_fades_update` | Every frame moves each fading sound one step towards its new loudness, and stops a background sound or team sound once it has faded out. |
| [8008DDA0](func_8008DDA0.c) | `sound_pause_all` | When the game is paused, silences every playing sound and stops the background-sound job. |
| [8008DF10](func_8008DF10.c) | `sound_resume_all` | After the pause, brings every sound back to its volume and restarts the background-sound job. |
| [8008DFF0](func_8008DFF0.c) | `sfx_play` | Plays one numbered sound effect at the chosen effects volume (used in 100 places). |
| [8008E0A0](func_8008E0A0.c) | `sfx_key_off_unused` | Leftover routine that would stop one of six numbered sounds; the game never uses it. |
| [8008E0E4](func_8008E0E4.c) | `ambient_play` | Starts a background sound in its slot, either at once or fading in over a number of frames. |
| [8008E288](func_8008E288.c) | `ambient_fade_to` | Makes a playing background sound slide to a new loudness over a number of frames. |
| [8008E370](func_8008E370.c) | `ambient_get_volume` | Tells how loud a background sound slot is now (0 if it is not playing). |
| [8008E3B8](func_8008E3B8.c) | `ambient_stop` | Stops a background sound and frees its slot. |
| [8008E434](func_8008E434.c) | `team_sfx_play` | Plays one of the 12 team-specific sounds (from the home or away team's own sound bank) at the effects volume, optionally fading it in, mainly for special-shot effects. |
| [8008E784](func_8008E784.c) | `team_sfx_stop` | Stops one of the 12 team-specific sounds (from the team's own sound bank, used by special shots) for the home or away team. |
| [8008E8B8](func_8008E8B8.c) | `sound_all_keys_off` | Instantly silences every note that is playing. |
| [8008E8D8](func_8008E8D8.c) | `sound_bank_load` | Loads a sound bank (header and samples, two archive files) into the sound chip, retrying until it works. |
| [8008E9E0](func_8008E9E0.c) | `vab_transfer_wait` | Waits up to one second for the sound samples to finish copying into the sound chip. |
| [8008EDBC](func_8008EDBC.c) | `ambient_start_crowd` | Starts (or brings back) the crowd noise over two seconds and starts the job that makes the crowd react to the play. |
| [8008EE54](func_8008EE54.c) | `crowd_react_calm` | Tells the crowd job there is nothing to react to, used after some penalty shoot-out kicks. (name and description are a best reading, not yet confirmed) |
| [8008EE60](func_8008EE60.c) | `crowd_react_shot` | Makes the crowd rise when a player shoots from the half he attacks, then groan if the shot is lost or cheer on if it goes in. (name and description are a best reading, not yet confirmed) |
| [8008EE70](func_8008EE70.c) | `crowd_react_goal` | Makes the crowd cheer for a goal and keep cheering while the goal scene lasts. (name and description are a best reading, not yet confirmed) |
| [8008EE80](func_8008EE80.c) | `crowd_react_hush` | Makes the crowd fall quiet for about a second when a special shot starts charging, then the noise comes back. (name and description are a best reading, not yet confirmed) |
| [8008EE90](func_8008EE90.c) | `crowd_react_strike` | Makes the crowd roar when a power or special shot is released, then react to how it ends. (name and description are a best reading, not yet confirmed) |
| [8008EEA0](func_8008EEA0.c) | `crowd_react_miss` | Makes the crowd groan when a shot is saved or missed, including penalty shoot-out kicks that fail. (name and description are a best reading, not yet confirmed) |
| [8008EEB0](func_8008EEB0.c) | `crowd_react_foul` | Makes the crowd react (slot 6 sound, about one second) when the referee stops play for a foul or offside. (name and description are a best reading, not yet confirmed) |
| [8008EEC0](func_8008EEC0.c) | `ambient_stop_crowd` | Fades the crowd noise out over two seconds and stops the crowd reaction job, at the end of a period or match. |

## team (31)

| piece | name | what it does |
|---|---|---|
| [800151D4](func_800151D4.c) | `formation_data_load` | Loads from the disc the positioning data of one team formation (where each player stands in each zone of the pitch). |
| [80015558](func_80015558.c) | `load_team_data` | Loads and keeps the data file of one team (archive file 0x11A + team: 20 player records of 0x20 bytes). |
| [8001557C](func_8001557C.c) | `load_team_textures` | Loads one extra picture set for each of the two teams playing (home in its place, away shifted), probably the faces/hair for the players' heads. (name and description are a best reading, not yet confirmed) |
| [800171E4](func_800171E4.c) | `team_skill_levels_set` | Before each match sets how strong each team plays (level 0-15): against the computer the player's side is fixed at 10 and the computer's level grows with the difficulty and the competition round; otherwise both sides get the same level from the difficulty. |
| [80019698](func_80019698.c) | `roster_swap_team0` | Swaps two players in team 0's 20-man squad list (squad set-up screen). |
| [8001971C](func_8001971C.c) | `squad_swap_players` | Swaps two players in a team's match squad of 20. |
| [80019894](func_80019894.c) | `match_team_records_reset` | At the start of a match clears both teams' counters of substitutions made, players sent off and cards shown, and stores team 1's attitude, formation and style in its team record. |
| [800198E8](func_800198E8.c) | `lineups_reset_both` | Resets both teams' line-up order to players 0-19 in order and clears their counters. |
| [80019B30](func_80019B30.c) | `lineup_is_outfield_starter` | Tells whether a squad member stands in one of the ten outfield places of his team's line-up (0 yes, -1 no), used to spot who was swapped in or out in the pause-menu line-up. |
| [80019B80](func_80019B80.c) | `lineup_find_player` | Tells in which of the 20 line-up places a squad member stands (20 if nowhere), used when applying line-up changes. |
| [80019BE0](func_80019BE0.c) | `substitution_record` | Records one substitution: puts the 'player in / player out' notice on screen and marks the outgoing player as substituted so he cannot come back. |
| [80019FB4](func_80019FB4.c) | `lineup_undo_pending_move` | When a player is sent off while a line-up change from the pause menu is still waiting to be applied, puts the player who was in that place back so the pending swap does not use the sent-off man. (name and description are a best reading, not yet confirmed) |
| [8001A34C](func_8001A34C.c) | `match_teams_reset` | At the start of every match gets both teams ready: gives team 1 its club's default formation and style, clears the goal log, works out each team's attitude, fills both teams' 11 position roles and resets substitutions, cards and line-ups. |
| [8001A3D4](func_8001A3D4.c) | `roster_random_condition` | Draws a random day-form value (0-4) for a squad player, from a percentage table chosen by an options setting; the keeper and some modes use the middle column. (name and description are a best reading, not yet confirmed) |
| [8001A468](func_8001A468.c) | `squad_find_starter` | Tells at which of the first 11 squad places a given player sits (11 if he is not a starter); used to find the team's special-shot star. |
| [80022B14](func_80022B14.c) | `set_piece_kicker_replace` | If the team's chosen kicker for corners, free kicks and penalties is no longer on the pitch, picks a replacement from the formation's candidates and remembers him as the new kicker. |
| [80024338](func_80024338.c) | `team_active_lists_build` | Makes the list of players actually on the pitch for each team, counting back from the last shirt slot. |
| [80028CC0](func_80028CC0.c) | `team_level_scale` | Scales a distance from the formation data by the strength level of the player's team (level 10, the human team in 1-player, keeps it as is). (name and description are a best reading, not yet confirmed) |
| [8004B278](func_8004B278.c) | `team_stats_boost` | Multiplies the abilities of a team's 10 outfield players on the pitch by a factor (x1.6 during a power-up, x1.0 to restore). |
| [80079578](func_80079578.c) | `player_record_index_get` | Tells which record of the team data file belongs to a player on the pitch. |
| [800795C0](func_800795C0.c) | `lineup_player_stats_get` | Gives the ability record of the player in a given lineup position of a team. |
| [8007962C](func_8007962C.c) | `lineup_player_name_get` | Gives the name of the player in a given lineup position of a team (for menus and screens). |
| [80079B4C](func_80079B4C.c) | `lineup_player_sent_off` | Tells whether the player in a given place of a team's line-up has been sent off, so the line-up screen can mark him and keep him out. (name and description are a best reading, not yet confirmed) |
| [80079BAC](func_80079BAC.c) | `team_player_name_get` | Gives the name of player number n straight from a team's data file. |
| [80086E70](func_80086E70.c) | `hud_team_names_draw` | Draws the two teams' short names at the top of the screen on a grey box, in the order they are playing. |
| [80086F40](func_80086F40.c) | `team_name_label_draw` | Draws a team's short name label (a 32x12 picture) at a screen spot; used in the match overlay, shootout and result screens. |
| [8008A56C](func_8008A56C.c) | `team_attitude_update` | Chooses how attacking or defensive each computer-controlled team plays, from its club, the period, the time and the score, before each restart of play. |
| [8008A768](func_8008A768.c) | `team_player_roles_set` | Fills a team's 11 players' tactical roles from its formation number and style (one of three tables). |
| [8008A840](func_8008A840.c) | `team0_tactics_default` | Gives team 0 its club's default formation and style from the club table and resets its attitude to neutral. |
| [8008A894](func_8008A894.c) | `team1_tactics_default` | Gives team 1 its club's default formation and style from the club table and resets its attitude to neutral. |
| [80091D5C](func_80091D5C.c) | `match_kits_choose` | Decides which kit each team wears (first or second, to avoid a colour clash) and which goalkeeper kit each one uses, from a team-vs-team table. |

## camera (31)

| piece | name | what it does |
|---|---|---|
| [800151FC](func_800151FC.c) | `camera_init_projection` | Sets up the 3D camera lens (screen distance 800), the camera view and the near clipping distance. |
| [80024618](func_80024618.c) | `camera_aim_nudge_by_owner_unused` | Would shift the camera's aim point a little along the pitch depending on where the ball carrier is on screen and which team is asked; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) |
| [800762CC](func_800762CC.c) | `camera_blend_timer_clear` | Cancels a pending timed camera glide when a special shot ends, so the match camera goes back to its normal smooth following. (name and description are a best reading, not yet confirmed) |
| [800762D8](func_800762D8.c) | `camera_shake_start` | Starts a camera shake of a given strength; used when a heavy object dropped by a special shot hits the ground. |
| [800762E4](func_800762E4.c) | `camera_mode_set` | Switches the match camera to a mode; modes 0-2 are the three camera views the player picks in the pause menu, and start the normal following camera job. |
| [80076C04](func_80076C04.c) | `camera_limits_from_preset` | Loads the four edges the camera may move within from the settings of the chosen camera view. |
| [80076C5C](func_80076C5C.c) | `camera_cutscene_end` | Ends a special camera shot (if one is playing) and puts back the camera view the player chose, unfreezing the match if it was frozen for the shot. |
| [80076CD8](func_80076CD8.c) | `camera_script_start` | Starts one of the game's scripted camera moves by number (used for kick-offs, restarts and scenes). |
| [80076D38](func_80076D38.c) | `camera_special_scene_start` | Starts the special camera shot that goes with a special shot, if that shot has one and none is already playing. |
| [80076DD4](func_80076DD4.c) | `camera_script_task` | The camera job that plays a camera script from start to end and then keeps the camera moving each frame. |
| [80076E78](func_80076E78.c) | `camera_reset` | Puts the camera back to a starting state looking at the ball from a given angle and distance with default limits; nothing in the game calls it. (name and description are a best reading, not yet confirmed) |
| [8007717C](func_8007717C.c) | `camera_focus_set` | Chooses what the camera looks at: one of the 22 players, the ball, or the special-shot object, used by scripted scenes. |
| [80077194](func_80077194.c) | `camera_yaw_set` | Sets the direction the camera looks from around its target (its turn around the pitch); set-piece scenes swing it behind the kicker while he aims. |
| [80077BC0](func_80077BC0.c) | `camera_update_frame` | Each frame moves the camera in the way its current mode says, then waits for the next frame. |
| [80077D68](func_80077D68.c) | `camera_orbit_update_moving` | Updates the camera when it circles around a point that is itself sliding along, during scripted camera moves. (name and description are a best reading, not yet confirmed) |
| [80077E8C](func_80077E8C.c) | `camera_follow_update` | Each frame moves the scripted camera after the object it follows (a player, or the ball/free path) and updates the view. (name and description are a best reading, not yet confirmed) |
| [8007801C](func_8007801C.c) | `camera_orbit_update` | Updates the camera when it circles around a fixed point, easing its distance and angles, during scripted camera moves. (name and description are a best reading, not yet confirmed) |
| [800780F4](func_800780F4.c) | `camera_free_update` | Updates the camera when its own position glides along and it turns to keep looking at its target, during scripted camera moves. (name and description are a best reading, not yet confirmed) |
| [800781C4](func_800781C4.c) | `cam_axis_step` | Moves one camera value by its speed and acceleration, stopping exactly on a target if asked to. |
| [800782E0](func_800782E0.c) | `cam_angle_step` | Turns one camera angle by its turning speed and acceleration, stopping exactly on a target angle if asked to. |
| [800785E4](func_800785E4.c) | `camera_look_at_target_set` | Works out the point the scripted camera looks at this frame (the ball, a player, halfway between the ball and the player who owns it, or a stored spot), keeps it inside the pitch limits and turns it into the camera target. |
| [80078808](func_80078808.c) | `camera_smooth_apply` | Moves the camera a step towards where it should be and eases its angles towards their targets, then writes the final camera position and viewing direction used to draw the match. |
| [800789D8](func_800789D8.c) | `camera_eye_from_angles` | Works out where the camera stands from the point it looks at, its two angles and its distance. |
| [80078AC0](func_80078AC0.c) | `camera_angles_from_eye` | Works out the camera's angles and distance from where it stands and where it looks, keeping the distance within limits. |
| [80078BE4](func_80078BE4.c) | `cam_script_read_word` | Reads the next 4-byte number from the running camera script. |
| [80078C1C](func_80078C1C.c) | `cam_script_read_word_mirrored` | Reads the next 4-byte number from the running camera script, flipped when the action happens on the other side of the pitch. |
| [80078C84](func_80078C84.c) | `cam_script_read_angle` | Reads the next 2-byte value (angle) from the running camera script. |
| [80078CBC](func_80078CBC.c) | `cam_script_read_angle_mirrored` | Reads the next angle from the running camera script, turned half round when the action happens on the other side of the pitch. |
| [80078D30](func_80078D30.c) | `cam_script_read_short` | Reads the next 2-byte number from the running camera script. |
| [8008B164](func_8008B164.c) | `goal_scene_view_init` | Sets the fixed camera view used by the goal-celebration 3D effect (eye 2000 in front, looking at -4000). |
| [80093B4C](func_80093B4C.c) | `scene_camera_follow` | In a scripted match scene, points the camera at the chosen actor (a player, the referee, the ball or one of the scene's two stars) so the shot follows him. |

## cup (29)

| piece | name | what it does |
|---|---|---|
| [800142C4](func_800142C4.c) | `movie_play` | Loads the movie-player program from the disc and plays one movie; in the rebuilt code it is only used for the cup-winner ending movies. |
| [80014384](func_80014384.c) | `any_ending_seen` | Tells whether at least one of the three cup-winner ending movies has already been unlocked, so the next ending may be skipped with a button. |
| [80015B98](func_80015B98.c) | `cup_group_script_start` | Starts the 2D animation that shows one of the eight cup groups (four teams each) on the group-table screen. |
| [80015C94](func_80015C94.c) | `tournament_round_screen` | Shows the cup screen before a match (group table in the first three rounds, knockout bracket later), with the play/save/quit menu when asked. |
| [800176B8](func_800176B8.c) | `cup_won_ending` | After the player wins the Cup (groups + knockout), plays his team's ending movie, unlocks hidden team 34 in team select and goes to the memory-card save. |
| [80017760](func_80017760.c) | `league_won_ending` | After the player finishes first in the 8-team League, plays his team's ending movie, unlocks hidden team 32 in team select and goes to the memory-card save. |
| [80017808](func_80017808.c) | `knockout_won_ending` | After the player wins the 16-team Knockout, plays his team's ending movie, unlocks hidden team 33 in team select and goes to the memory-card save. |
| [80017A70](func_80017A70.c) | `competition_over_screen` | Shows the 'game over' animation when the player is knocked out of (or does not win) a competition, then returns to the menus. |
| [80018088](func_80018088.c) | `group_team_points` | Gives one team of a group (or of the league) with its total points so far, for the standings and for deciding who goes through. |
| [8001813C](func_8001813C.c) | `group_pick_higher_pair` | Of two teams in a group keeps the one with more points; on equal points prefers the player's team, then team number 1, then the team with the higher built-in strength. |
| [80018228](func_80018228.c) | `group_order_pair` | Puts two teams of a group in standing order, swapping them when the second one ranks higher (helper for finding the top two). |
| [800182A4](func_800182A4.c) | `group_top_two` | Works out which two teams finish first and second in a cup group. |
| [800185D8](func_800185D8.c) | `group_simulate_matchday` | Plays out by chance all computer matches of one group on a given matchday of the Cup group stage. |
| [800186A0](func_800186A0.c) | `group_set_result_matchday` | Writes the player's own Cup group result (win, loss or draw) against that matchday's opponent into the group table. |
| [80018818](func_80018818.c) | `group_result_grid` | Gives the whole result grid of the first group; nothing in the game calls it. (name and description are a best reading, not yet confirmed) |
| [80018844](func_80018844.c) | `group_opponent_on_matchday` | Tells which team a team meets on a given matchday of its Cup group (the fixed 4-team round-robin). |
| [800189D0](func_800189D0.c) | `knockout_team_count` | Tells how many teams started the knockout phase (16 in Cup and Knockout), so the bracket screen knows how many rounds to draw. |
| [80018A10](func_80018A10.c) | `knockout_round_list` | Gives the list of teams of a given knockout round already reached (for drawing the bracket). |
| [80018A4C](func_80018A4C.c) | `knockout_init` | Starts a knockout phase with a list of N teams at round 0. |
| [80018AB0](func_80018AB0.c) | `knockout_advance_round` | Plays out a knockout round: the player's team always goes through, every other tie is decided by a coin toss; returns how many teams are left. |
| [80018C9C](func_80018C9C.c) | `cup_groups_init` | Starts the Cup: numbers the group slots so that each team plays in group 'team id / 4', and notes the player's team. |
| [80018CD0](func_80018CD0.c) | `next_opponent` | Tells the player's next Cup opponent: from his group in the first 3 rounds, from the bracket afterwards. |
| [80018E08](func_80018E08.c) | `knockout_init16` | Starts the 16-team Knockout competition with the 16 teams just drawn. |
| [80018E50](func_80018E50.c) | `knockout_opponent_call` | Just asks for the knockout opponent (thin wrapper). |
| [80018E70](func_80018E70.c) | `knockout_advance_round_call` | Just runs the next knockout round (wrapper used by the cup front end). |
| [80018E90](func_80018E90.c) | `league8_init` | Sets up a single 8-team league, putting the player's team at a random place if it is not already in the list. |
| [800190CC](func_800190CC.c) | `league_play_matchday` | Plays one league matchday: computer-vs-computer games are simulated and the player's own result is written in. |
| [8008FC18](func_8008FC18.c) | `tournament_new_start` | Starts a new competition: the player picks his team, then the draw is made, the first opponent chosen and both squads set up. |
| [8008FD9C](func_8008FD9C.c) | `tournament_continue_load` | Continues a saved competition by loading it from the memory card (one save type per competition). |

## cd (21)

| piece | name | what it does |
|---|---|---|
| [8001383C](func_8001383C.c) | `archive_check_stub` | Empty check on a file just read from the disc that always answers OK (leftover of a removed integrity check). |
| [80014B7C](func_80014B7C.c) | `archive_read_entry` | Reads one numbered file out of the big disc archive CDALL.BIN (578 files) into memory. |
| [80014B9C](func_80014B9C.c) | `archive_load_keep` | Loads a numbered archive file into free memory and keeps it there. |
| [80014C04](func_80014C04.c) | `archive_load_temp` | Loads a numbered archive file into free memory just for a moment (not kept). |
| [8005931C](func_8005931C.c) | `special_fx_load_common_pics_unused` | Would load 26 shared special-shot effect pictures from the disc into video memory, but nothing in the shipped game ever calls it. |
| [80059674](func_80059674.c) | `special_fx_load_test_models_unused` | Would load a fixed set of three effect 3D models into both teams' effect slots, a leftover test loader that the shipped game never calls. |
| [8008C5D4](func_8008C5D4.c) | `cd_load_queue_pop` | Removes the first entry from the CD job's background file-load queue (files to read from the disc, some sent straight to video memory). (name and description are a best reading, not yet confirmed) |
| [8008C6CC](func_8008C6CC.c) | `cd_load_queue_push_file` | Adds a file to the CD job's background loading queue, to be read from the disc into a given memory place; nothing in the game uses it. |
| [8008C7B0](func_8008C7B0.c) | `cd_load_queue_contains` | Tells whether a given disc file is still waiting in the CD job's background loading queue (-1 yes, 0 no); nothing in the game uses it. |
| [8008C808](func_8008C808.c) | `cd_load_queue_push_picture` | Adds a picture file to the CD job's background loading queue, to be read from the disc and sent straight to video memory; nothing in the game uses it. |
| [8008CA54](func_8008CA54.c) | `cd_search_file_retry` | Looks for a file on the game disc by name and keeps trying, resetting the CD drive every 100 failed tries, until it is found. |
| [8008CACC](func_8008CACC.c) | `archive_read_entry_cd` | Reads one numbered file from the CDALL.BIN archive off the disc, switching the drive to data mode first and clearing music requests after. |
| [8008CBCC](func_8008CBCC.c) | `cd_seek_wait` | Tells the CD drive where to read and waits up to about 100 frames for it, resetting the drive if it hangs. |
| [8008CC54](func_8008CC54.c) | `cd_mode_data` | Switches the CD drive to fast data reading (after music played), unless it already is. |
| [8008CCAC](func_8008CCAC.c) | `cd_read_sectors_wait` | Reads sectors from the disc and waits (frame by frame) until done; -1 on error. |
| [8008CD70](func_8008CD70.c) | `archive_offset_to_cdpos` | Turns a byte position inside the archive into the disc's minute/second/sector address. |
| [8008CF20](func_8008CF20.c) | `cd_mode_audio` | Switches the CD drive to music playing mode at the chosen volume. |
| [8008D33C](func_8008D33C.c) | `cd_get_status` | Asks the CD drive for its status, retrying and resetting the drive until it answers. |
| [8008D3B8](func_8008D3B8.c) | `cd_command_retry` | Sends a command to the CD drive, retrying until the drive accepts it. |
| [8008D5A0](func_8008D5A0.c) | `exe_load_from_disc` | Finds a program file on the disc and reads its header and then its code into memory, retrying up to 10 times. |
| [8008D67C](func_8008D67C.c) | `cd_read_blocking` | Sets the drive speed mode and reads a file's sectors, waiting for the screen between checks. |

## text (17)

| piece | name | what it does |
|---|---|---|
| [80029E38](func_80029E38.c) | `caption_select` | Picks which of the 8 match caption banners to show (the words that appear for a restart or event) and restarts its 30-frame display count. |
| [80029E4C](func_80029E4C.c) | `caption_sprite_draw` | Draws the current match caption banner centred on the screen each frame, for 30 frames, then says it is over. |
| [80075244](func_80075244.c) | `text_draw_plain` | Writes a line of text on screen at x,y in normal colour. |
| [80075280](func_80075280.c) | `text_draw` | Writes a line of text (up to 128 letters) on screen at a chosen place and colour; the base of the game's menu and message writing. |
| [80075374](func_80075374.c) | `text_draw_name10` | Writes a name of up to 10 letters (player or team name) on screen with a given colour. |
| [80075464](func_80075464.c) | `text_draw_packed` | Writes a ready-made coded text (length and width stored up front) on screen; used for the texts attached to 2D screen objects (menus, captions). |
| [80075890](func_80075890.c) | `num_to_2digits` | Turns a number into two digits of text, showing 99 at most. |
| [800758D8](func_800758D8.c) | `bcd_byte_to_ascii` | Turns a two-digit coded number into its two text digits. |
| [80075A24](func_80075A24.c) | `num_to_2digits_5a24` | Writes a number as two printable digit characters (e.g. 07) for on-screen text. |
| [8008895C](func_8008895C.c) | `caption_clear` | Removes the big match caption picture (like CORNER or OFFSIDE) from the screen at once. |
| [80088968](func_80088968.c) | `caption_show` | Puts one of the big match caption pictures (corner, foul, throw-in, half time...) in the middle of the screen for 30 frames. |
| [80088990](func_80088990.c) | `caption_tick` | Every frame draws the current match caption picture while its time lasts, then switches it off. |
| [800889C8](func_800889C8.c) | `sub_notice_clear` | Empties the substitution notice queue so no substitution box is shown. |
| [800889E0](func_800889E0.c) | `sub_notice_push` | Adds a substitution (team, player going off, player coming on) to the queue of notices shown one at a time for 60 frames each, up to 6 waiting. |
| [80095CC4](func_80095CC4.c) | `score_digit_get` | Gives the tens or units digit of a team's score (capped at 99) so screen scripts can draw the score with digit pictures. |
| [800961FC](func_800961FC.c) | `sprite_draw_text` | Draws the text attached to a 2D screen object in its colour. |
| [80096298](func_80096298.c) | `sprite_draw_player_name` | Draws the name of a player of a team on screen, taken from the team's data file. |

## task (5)

| piece | name | what it does |
|---|---|---|
| [800143E0](func_800143E0.c) | `task_init_all` | Empties all 40 slots of the game's little job (multitasking) table when the game starts. |
| [80014430](func_80014430.c) | `task_run_all` | Every frame walks the 40 job slots: counts down the sleeping ones and wakes them at zero, and lets the ready ones run their next step. |
| [80014644](func_80014644.c) | `task_start_arg3` | Starts a background task and hands it three values to work with. |
| [8001477C](func_8001477C.c) | `task_set_sleep` | Changes how many frames a sleeping job still has to wait; used only by the left-in developer cheat to freeze two jobs for 15 seconds. |
| [800147E4](func_800147E4.c) | `task_return_exit` | The place a job's routine returns to when it finishes: it closes that job's slot. |

## memcard (4)

| piece | name | what it does |
|---|---|---|
| [800141E8](func_800141E8.c) | `memcard_overlay_run` | Loads the memory-card program from the disc and runs its screen (load, save options or cup progress), then returns its answer. |
| [80017AE8](func_80017AE8.c) | `memcard_load_competition` | Runs the memory-card screen to load a saved competition, then rebuilds the menu screen and puts back the two sound volumes stored in the loaded options. |
| [80017B5C](func_80017B5C.c) | `memcard_save_competition` | Runs the memory-card screen to save the cup, league or knockout in progress, then rebuilds the competition screen so the player can carry on. |
| [8001A5B8](func_8001A5B8.c) | `save_data_unpack` | Restores game data from a memory-card buffer: either the options, or a cup in progress (team 0's squad, team records, the two teams, round, 16 cup entries). |

## boot (4)

| piece | name | what it does |
|---|---|---|
| [800178B0](func_800178B0.c) | `title_intro_skippable` | Plays the title animation with the first music track at start-up; after one second Start or Cross jumps straight to its end; says whether it was skipped. (name and description are a best reading, not yet confirmed) |
| [800179B4](func_800179B4.c) | `opening_logo_screen` | Shows an opening still-and-animation screen at start-up and waits until it ends or the player presses Start/Cross; with argument 1 it just draws it without waiting. (name and description are a best reading, not yet confirmed) |
| [8008D4F0](func_8008D4F0.c) | `exec_program_by_index` | Leaves the main program and starts one of the game's other programs on the disc (e.g. ANIM.EXE) chosen by number. |
| [8008D524](func_8008D524.c) | `exec_program` | Loads another PlayStation program from the disc and jumps into it, ending the main game program. |

## not described yet (356)

[80013324](func_80013324.c), [80013700](func_80013700.c), [80013864](func_80013864.c), [80013D98](func_80013D98.c), [80014CB4](func_80014CB4.c), [8001548C](func_8001548C.c), [80015680](func_80015680.c), [80015D08](func_80015D08.c), [80015F2C](func_80015F2C.c), [8001620C](func_8001620C.c), [800165B8](func_800165B8.c), [80016AB0](func_80016AB0.c), [80016C94](func_80016C94.c), [80016F74](func_80016F74.c), [80017310](func_80017310.c), [800175EC](func_800175EC.c), [80017BAC](func_80017BAC.c), [80017D58](func_80017D58.c), [80018D08](func_80018D08.c), [80019000](func_80019000.c), [800192BC](func_800192BC.c), [80019960](func_80019960.c), [80019C8C](func_80019C8C.c), [8001A0C4](func_8001A0C4.c), [8001A80C](func_8001A80C.c), [8001AA68](func_8001AA68.c), [8001ADE4](func_8001ADE4.c), [8001B4A4](func_8001B4A4.c), [8001B62C](func_8001B62C.c), [8001BA48](func_8001BA48.c), [8001BC40](func_8001BC40.c), [8001BE50](func_8001BE50.c), [8001C0D0](func_8001C0D0.c), [8001C234](func_8001C234.c), [8001C3F0](func_8001C3F0.c), [8001C598](func_8001C598.c), [8001C8EC](func_8001C8EC.c), [8001CC6C](func_8001CC6C.c), [8001D2E8](func_8001D2E8.c), [8001D768](func_8001D768.c), [8001D7D8](func_8001D7D8.c), [8001DE8C](func_8001DE8C.c), [8001EBEC](func_8001EBEC.c), [8001EDFC](func_8001EDFC.c), [8001FD70](func_8001FD70.c), [8002017C](func_8002017C.c), [800203A4](func_800203A4.c), [800205D8](func_800205D8.c), [800206F4](func_800206F4.c), [8002090C](func_8002090C.c), [80021110](func_80021110.c), [80021424](func_80021424.c), [800221DC](func_800221DC.c), [8002230C](func_8002230C.c), [80022644](func_80022644.c), [80022E90](func_80022E90.c), [80023104](func_80023104.c), [80023C44](func_80023C44.c), [80023F3C](func_80023F3C.c), [800242C0](func_800242C0.c), [800244AC](func_800244AC.c), [8002485C](func_8002485C.c), [80024888](func_80024888.c), [800248A8](func_800248A8.c), [80024BDC](func_80024BDC.c), [80025150](func_80025150.c), [80025794](func_80025794.c), [80025C7C](func_80025C7C.c), [80025DC4](func_80025DC4.c), [80026178](func_80026178.c), [800266E0](func_800266E0.c), [80026CF4](func_80026CF4.c), [80027524](func_80027524.c), [80027BC4](func_80027BC4.c), [80029300](func_80029300.c), [8002968C](func_8002968C.c), [80029F64](func_80029F64.c), [8002A0DC](func_8002A0DC.c), [8002A488](func_8002A488.c), [8002A4F8](func_8002A4F8.c), [8002AB24](func_8002AB24.c), [8002B0E4](func_8002B0E4.c), [8002B778](func_8002B778.c), [8002BB74](func_8002BB74.c), [8002BDD4](func_8002BDD4.c), [8002C450](func_8002C450.c), [8002CA14](func_8002CA14.c), [8002D0D0](func_8002D0D0.c), [8002DEA0](func_8002DEA0.c), [8002EED0](func_8002EED0.c), [8002F298](func_8002F298.c), [8002F4EC](func_8002F4EC.c), [8002F9DC](func_8002F9DC.c), [8002FA94](func_8002FA94.c), [8002FC84](func_8002FC84.c), [8002FE50](func_8002FE50.c), [80030138](func_80030138.c), [800306B0](func_800306B0.c), [800308F8](func_800308F8.c), [80030D10](func_80030D10.c), [80030D74](func_80030D74.c), [80030EE4](func_80030EE4.c), [80031838](func_80031838.c), [80031AFC](func_80031AFC.c), [80031F54](func_80031F54.c), [80032314](func_80032314.c), [80032B4C](func_80032B4C.c), [80033078](func_80033078.c), [800336A0](func_800336A0.c), [80033AF8](func_80033AF8.c), [80033D94](func_80033D94.c), [8003426C](func_8003426C.c), [800344E4](func_800344E4.c), [80034868](func_80034868.c), [80035264](func_80035264.c), [800355CC](func_800355CC.c), [80035A00](func_80035A00.c), [80036074](func_80036074.c), [80036434](func_80036434.c), [800366AC](func_800366AC.c), [80036AC0](func_80036AC0.c), [80037E28](func_80037E28.c), [8003813C](func_8003813C.c), [80038784](func_80038784.c), [80038AEC](func_80038AEC.c), [80039128](func_80039128.c), [8003943C](func_8003943C.c), [80039620](func_80039620.c), [80039D38](func_80039D38.c), [8003A228](func_8003A228.c), [8003AA1C](func_8003AA1C.c), [8003AD4C](func_8003AD4C.c), [8003B4B8](func_8003B4B8.c), [8003B9F4](func_8003B9F4.c), [8003C128](func_8003C128.c), [8003C3FC](func_8003C3FC.c), [8003E308](func_8003E308.c), [8003E82C](func_8003E82C.c), [8003E9E4](func_8003E9E4.c), [8003F31C](func_8003F31C.c), [8003F688](func_8003F688.c), [8003FA58](func_8003FA58.c), [8003FE70](func_8003FE70.c), [800402A4](func_800402A4.c), [80040A2C](func_80040A2C.c), [80040CFC](func_80040CFC.c), [80041078](func_80041078.c), [800417E0](func_800417E0.c), [80041D74](func_80041D74.c), [80042120](func_80042120.c), [80042668](func_80042668.c), [80042818](func_80042818.c), [80042CB8](func_80042CB8.c), [80043634](func_80043634.c), [8004392C](func_8004392C.c), [80043BF0](func_80043BF0.c), [800440B8](func_800440B8.c), [8004478C](func_8004478C.c), [80044E50](func_80044E50.c), [80045078](func_80045078.c), [80045608](func_80045608.c), [80045C30](func_80045C30.c), [80046084](func_80046084.c), [800462C4](func_800462C4.c), [800465B0](func_800465B0.c), [80046A20](func_80046A20.c), [80046C20](func_80046C20.c), [8004703C](func_8004703C.c), [800474A8](func_800474A8.c), [800476E0](func_800476E0.c), [800479D8](func_800479D8.c), [80047F84](func_80047F84.c), [80048428](func_80048428.c), [80048B38](func_80048B38.c), [80048EA8](func_80048EA8.c), [80049074](func_80049074.c), [800492F0](func_800492F0.c), [80049748](func_80049748.c), [80049A68](func_80049A68.c), [80049DCC](func_80049DCC.c), [8004A22C](func_8004A22C.c), [8004A680](func_8004A680.c), [8004A978](func_8004A978.c), [8004AE88](func_8004AE88.c), [8004B9B0](func_8004B9B0.c), [8004BB44](func_8004BB44.c), [8004BCA0](func_8004BCA0.c), [8004C3B4](func_8004C3B4.c), [8004CAC8](func_8004CAC8.c), [8004CEF4](func_8004CEF4.c), [8004D1A8](func_8004D1A8.c), [8004E4D0](func_8004E4D0.c), [8004E6C8](func_8004E6C8.c), [8004EDA0](func_8004EDA0.c), [8004F104](func_8004F104.c), [8004F280](func_8004F280.c), [8004FA94](func_8004FA94.c), [8004FDCC](func_8004FDCC.c), [800500F4](func_800500F4.c), [80050B10](func_80050B10.c), [80051160](func_80051160.c), [8005A508](func_8005A508.c), [8005A638](func_8005A638.c), [8005ABCC](func_8005ABCC.c), [8005B094](func_8005B094.c), [8005B458](func_8005B458.c), [8005B820](func_8005B820.c), [8005BDC4](func_8005BDC4.c), [8005C6D4](func_8005C6D4.c), [8005D2B0](func_8005D2B0.c), [8005D878](func_8005D878.c), [8005DC64](func_8005DC64.c), [8005E084](func_8005E084.c), [8005E34C](func_8005E34C.c), [8005EDD8](func_8005EDD8.c), [8005F4A0](func_8005F4A0.c), [8005F6C8](func_8005F6C8.c), [80060110](func_80060110.c), [80060568](func_80060568.c), [80060A74](func_80060A74.c), [80061050](func_80061050.c), [800614A0](func_800614A0.c), [80061888](func_80061888.c), [800623C8](func_800623C8.c), [80062768](func_80062768.c), [80062830](func_80062830.c), [80062CF4](func_80062CF4.c), [80062ED4](func_80062ED4.c), [80063374](func_80063374.c), [8006365C](func_8006365C.c), [800642CC](func_800642CC.c), [80064710](func_80064710.c), [80064A1C](func_80064A1C.c), [80064D1C](func_80064D1C.c), [80064FF8](func_80064FF8.c), [80065B14](func_80065B14.c), [80066A28](func_80066A28.c), [80066EFC](func_80066EFC.c), [800679EC](func_800679EC.c), [80068098](func_80068098.c), [800682B4](func_800682B4.c), [80068E38](func_80068E38.c), [80068F68](func_80068F68.c), [80069748](func_80069748.c), [80069A28](func_80069A28.c), [8006A054](func_8006A054.c), [8006A5A8](func_8006A5A8.c), [8006AAB4](func_8006AAB4.c), [8006B110](func_8006B110.c), [8006B614](func_8006B614.c), [8006B6D0](func_8006B6D0.c), [8006B9F8](func_8006B9F8.c), [8006BC40](func_8006BC40.c), [8006C580](func_8006C580.c), [8006CD20](func_8006CD20.c), [8006D324](func_8006D324.c), [8006D79C](func_8006D79C.c), [8006D9BC](func_8006D9BC.c), [8006DF6C](func_8006DF6C.c), [8006E544](func_8006E544.c), [8006EBEC](func_8006EBEC.c), [8006EDA0](func_8006EDA0.c), [8006F804](func_8006F804.c), [8006FF18](func_8006FF18.c), [800700D4](func_800700D4.c), [80070E9C](func_80070E9C.c), [800710D4](func_800710D4.c), [80071CBC](func_80071CBC.c), [8007226C](func_8007226C.c), [80072460](func_80072460.c), [800728B4](func_800728B4.c), [80072CF0](func_80072CF0.c), [80073078](func_80073078.c), [8007350C](func_8007350C.c), [80074890](func_80074890.c), [80074B3C](func_80074B3C.c), [80074D6C](func_80074D6C.c), [800751E0](func_800751E0.c), [80075210](func_80075210.c), [800754D4](func_800754D4.c), [8007553C](func_8007553C.c), [80076234](func_80076234.c), [80076330](func_80076330.c), [80076F50](func_80076F50.c), [800771A0](func_800771A0.c), [80078448](func_80078448.c), [80079A94](func_80079A94.c), [80079C34](func_80079C34.c), [8007A0D8](func_8007A0D8.c), [8007A270](func_8007A270.c), [8007AEAC](func_8007AEAC.c), [8007B4F0](func_8007B4F0.c), [8007BC54](func_8007BC54.c), [8007BE60](func_8007BE60.c), [8007C154](func_8007C154.c), [8007C35C](func_8007C35C.c), [8007CC18](func_8007CC18.c), [8007CE50](func_8007CE50.c), [8007D490](func_8007D490.c), [8007DFBC](func_8007DFBC.c), [8007E218](func_8007E218.c), [8007E5E4](func_8007E5E4.c), [8007E750](func_8007E750.c), [8007E98C](func_8007E98C.c), [8007F300](func_8007F300.c), [8007F9F4](func_8007F9F4.c), [8007FCCC](func_8007FCCC.c), [80080684](func_80080684.c), [80080E08](func_80080E08.c), [800815F8](func_800815F8.c), [80081B70](func_80081B70.c), [800825FC](func_800825FC.c), [80082AE4](func_80082AE4.c), [80082E90](func_80082E90.c), [800832C8](func_800832C8.c), [80083AA8](func_80083AA8.c), [80083E10](func_80083E10.c), [80084ABC](func_80084ABC.c), [80084C68](func_80084C68.c), [8008518C](func_8008518C.c), [80085478](func_80085478.c), [800858E4](func_800858E4.c), [80085AC0](func_80085AC0.c), [80086190](func_80086190.c), [80086740](func_80086740.c), [80087050](func_80087050.c), [80087480](func_80087480.c), [80087B2C](func_80087B2C.c), [8008820C](func_8008820C.c), [80088480](func_80088480.c), [80088A30](func_80088A30.c), [80088F10](func_80088F10.c), [800890BC](func_800890BC.c), [800898F4](func_800898F4.c), [80089BF8](func_80089BF8.c), [8008A9BC](func_8008A9BC.c), [8008AC98](func_8008AC98.c), [8008AE7C](func_8008AE7C.c), [8008B5D0](func_8008B5D0.c), [8008BD8C](func_8008BD8C.c), [8008C128](func_8008C128.c), [8008C288](func_8008C288.c), [8008C8A8](func_8008C8A8.c), [8008CD04](func_8008CD04.c), [8008CE64](func_8008CE64.c), [8008E684](func_8008E684.c), [8008EF10](func_8008EF10.c), [8008FAC0](func_8008FAC0.c), [8008FE6C](func_8008FE6C.c), [80090414](func_80090414.c), [80091238](func_80091238.c), [80091E98](func_80091E98.c), [800926E0](func_800926E0.c), [80092C38](func_80092C38.c), [80094340](func_80094340.c), [80094870](func_80094870.c)
