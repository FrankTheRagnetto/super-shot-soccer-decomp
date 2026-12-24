/* team_special_fx_load - Before a match, loads the special-shot effect picture and 3D models of one team (home or away) so its special-shot effects can be drawn. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { u16 code; u16 arg; } Entry;
typedef struct { u8 data[0x18]; } Rec;
extern Entry D_800D56D4[];
extern Rec D_800E97E0[];
extern s32 archive_load_temp(u16);
extern void tim_upload_offset(s32, s32, s32, s32, s32);
extern void model_load_slot(u16, s32);
extern void model_uv_shift_away(Rec *);

void team_special_fx_load(u8 id, u8 side) {
    Entry *e;
    s32 idx;
    s32 x;
    s32 y;

    e = D_800D56D4;
    if (side == 0) {
        idx = 0x1DC;
        x = 0;
        y = 0;
    } else {
        idx = 0x1E1;
        x = 0x40;
        y = 0x20;
    }
    while (e->code != 0x26) {
        if (id != e->code) {
            e++;
        } else {
            e++;
            for (; e->code >= 0x24; e++) {
                if (e->code == 0x24) {
                    tim_upload_offset(archive_load_temp(e->arg), x, 0, y, 0);
                }
                if (e->code == 0x25) {
                    model_load_slot(e->arg, idx);
                    if (side != 0) {
                        model_uv_shift_away(&D_800E97E0[idx]);
                    }
                    idx++;
                }
            }
        }
    }
}
