/* rosters_init_both - Before a new competition or friendly fills the player's kept 20-man squad and copies it into his match squad, fills the opponent's squad, and sets team 0's default formation, style and camera mode. */
typedef unsigned char u8; typedef int s32;

typedef struct { u8 unk0; u8 unk1; u8 unk2; u8 pad3[3]; u8 unk6; } Hdr;

extern Hdr D_800FA288;
extern u8 D_800FA298[];
extern u8 D_800FA3D8[];
extern u8 D_801028FC;
extern u8 D_80104770;
extern u8 D_800F77AE;
extern u8 D_800F7C5E;

void roster_init(void *);
void squad_kept_to_match_team0(void);
void team0_tactics_default(void);

void rosters_init_both(void) {
    roster_init(D_800FA298);
    squad_kept_to_match_team0();
    roster_init(D_800FA3D8);
    team0_tactics_default();
    D_800FA288.unk6 = 1;
    D_801028FC = 1;
    D_800FA288.unk0 = D_80104770;
    D_800FA288.unk1 = D_800F77AE;
    D_800FA288.unk2 = D_800F7C5E;
}
