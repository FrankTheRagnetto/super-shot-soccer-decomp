/* player_team_set_from_home - Makes the home team the player's team (team number capped at 31). */
typedef unsigned short u16;
extern u16 D_800E971C;
extern u16 D_800F0E8E;
u16 player_team_set_from_home(void) {
    u16 var_a0;

    var_a0 = D_800E971C;
    if (var_a0 >= 0x20U) {
        var_a0 = 0x1F;
    }
    D_800F0E8E = var_a0;
    return var_a0;
}

u16 player_team_get(void) {
    return D_800F0E8E;
}
