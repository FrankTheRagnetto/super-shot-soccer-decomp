/* team_positions_update - Moves the planned positions of both teams, one as the side with the ball and one as the defending side, by running each team's formation script. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 CdControl_v4(s32, u8 *, M2C_UNK *);             /* extern */
M2C_UNK CdInit_v4(u8 *);                            /* extern */
s32 CdPosToInt(u8 *);                               /* extern */
s32 CdReadSync_v5(M2C_UNK, M2C_UNK *);              /* extern */
M2C_UNK CdRead_v6(s32, s32, u8);                    /* extern */
s32 CdSearchFile_v4(u8 *, M2C_UNK (*)());           /* extern */
M2C_UNK ClearImage2_v3(s16 *, u8, u8, u8);          /* extern */
M2C_UNK ClearImage_v3(s16 *, u8, u8, u8);           /* extern */
M2C_UNK CompMatrix(u16 *, u16 *, u16 *);            /* extern */
void D_8002E3B0(u16 *arg0, u8 arg1, u16);           /* extern */
void D_8002EDB4(u16 *arg0, u8 arg1, u16);           /* extern */
void D_8002EE78(u16 *arg0, u8 arg1, u16);           /* extern */
void D_8002F298(u16 *arg0, u8 arg1, u16);           /* extern */
void D_8002F4EC(u16 *arg0, u8 arg1, u16);           /* extern */
void D_800344E4(u16 *arg0, u8 arg1, u16);           /* extern */
void D_80034824(u16 *arg0, u8 arg1, u16);           /* extern */
void D_80035264(u16 *arg0, u8 arg1, u16);           /* extern */
void D_80036074(u16 *arg0, u8 arg1, u16);           /* extern */
void D_80036370(u16 *arg0, u8 arg1, u16);           /* extern */
void D_80036434(u16 *arg0, u8 arg1, u16);           /* extern */
void D_8003B874(u16 *arg0, u8 arg1, u16);           /* extern */
void D_8003FA58(u16 *arg0, u8 arg1, u16);           /* extern */
void D_80049748(u16 *arg0, u8 arg1, u16);           /* extern */
void D_80049B68(u16 *arg0, u8 arg1, u16);           /* extern */
void D_80049C68(u16 *arg0, u8 arg1, u16);           /* extern */
void D_8004AD18(u16 *arg0, u8 arg1, u16);           /* extern */
void D_8004F564(u16 *arg0, u8 arg1, u16);           /* extern */
M2C_UNK DrawSync_v2(M2C_UNK);                       /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK Exec(void *, M2C_UNK, M2C_UNK);             /* extern */
M2C_UNK FntPrint_v5(s32, M2C_UNK (*)());            /* extern */
M2C_UNK GsDefDispBuff_v2(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK GsInit3D_v3();                              /* extern */
M2C_UNK GsInitCoordinate2_v3(M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK GsInitGraph2_v2(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK GsInitGraph_v2(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK GsMapModelingData_v3(void *);               /* extern */
M2C_UNK *GsPresetObject_v5(s32 *, M2C_UNK *);       /* extern */
M2C_UNK GsSetFlatLight_v4(M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK GsSetLightMode_v3(M2C_UNK);                 /* extern */
M2C_UNK GsSortClear_v4(u8, u8, u8, void *);         /* extern */
M2C_UNK GsSortSprite_v3(u16 *, void *, s32, s32 *); /* extern */
M2C_UNK MoveImage_v3(M2C_UNK *, s16, s16);          /* extern */
M2C_UNK ResetGraph_v5(M2C_UNK);                     /* extern */
M2C_UNK RotMatrix(s32 *);                           /* extern */
M2C_UNK RotMatrixY(s16, u16 *);                     /* extern */
M2C_UNK RotMatrixYXZ_gte(s16 *, u16 *, s32, s32);   /* extern */
M2C_UNK RotMatrixZYX_gte(u16 *, u16 *, void *, u16); /* extern */
M2C_UNK RotMatrix_gte(u16 *, u16 *);                /* extern */
M2C_UNK ScaleMatrix_v3(M2C_UNK, M2C_UNK *);         /* extern */
s8 SquareRoot0_v3(s32, s32, s32, s32, s32, s32);    /* extern */
s8 SquareRoot12_v3(s16);                            /* extern */
M2C_UNK SystemError(s32, M2C_UNK, s32);             /* extern */
M2C_UNK VSync_v3(M2C_UNK);                          /* extern */
s16 ratan2_v4(s8, s8, s32, s32, s32, s32);          /* extern */
s32 rcos_v3(s32, u16 *, u8 *, void *);              /* extern */
s32 rsin(s32, u32, s32, u16 *);                     /* extern */
M2C_UNK D_80010040();                               /* static */
M2C_UNK D_80010054();                               /* static */
M2C_UNK D_800103C8();                               /* static */
M2C_UNK D_80010E58();                               /* static */
M2C_UNK D_80010EF4();                               /* static */
M2C_UNK D_80010F90();                               /* static */
M2C_UNK D_80011134();                               /* static */
M2C_UNK D_80011734();                               /* static */
M2C_UNK D_80011748();                               /* static */
M2C_UNK GsSetLsMatrix_v2(M2C_UNK);                  /* static */
extern u8 D_800F0FA7;
extern M2C_UNK D_800F7C68;
extern u8 D_800F7C70;
extern s32 *D_800FB5A0;
extern s32 *D_800FB5A4;
extern M2C_UNK D_800FB5A8;
extern M2C_UNK D_800FB5D8;
extern u32 D_800FB614;
extern u32 D_800FB618;
extern s32 *D_800FB61C;
extern s32 *D_800FB620;
extern M2C_UNK D_800FC230;
extern M2C_UNK D_800FC250;


void team_positions_update(void) {
    if (D_800F7C70 == 0) {
        if (D_800F0FA7 == 0) {
            formation_script_run(&D_800FB5D8, 0, 0, D_800FB614, &D_800FC230);
            formation_script_run(&D_800FB5A8, 1, 0xB, D_800FB618, &D_800FC250);
            formation_targets_set(M2C_FIELD(&D_800F7C68, s32 *, 0), M2C_FIELD(&D_800F7C68, s32 *, 4), *D_800FB5A0, 0);
            formation_targets_set_mirrored(M2C_FIELD(&D_800F7C68, s32 *, 0), M2C_FIELD(&D_800F7C68, s32 *, 4), *D_800FB620, 0xB);
            return;
        }
        formation_script_run(&D_800FB5D8, 1, 0, D_800FB614, &D_800FC230);
        formation_script_run(&D_800FB5A8, 0, 0xB, D_800FB618, &D_800FC250);
        formation_targets_set_mirrored(M2C_FIELD(&D_800F7C68, s32 *, 0), M2C_FIELD(&D_800F7C68, s32 *, 4), *D_800FB5A0, 0);
        formation_targets_set(M2C_FIELD(&D_800F7C68, s32 *, 0), M2C_FIELD(&D_800F7C68, s32 *, 4), *D_800FB620, 0xB);
        return;
    }
    if (D_800F0FA7 == 0) {
        formation_script_run(&D_800FB5D8, 1, 0xB, D_800FB618, &D_800FC250);
        formation_script_run(&D_800FB5A8, 0, 0, D_800FB614, &D_800FC230);
        formation_targets_set_mirrored(M2C_FIELD(&D_800F7C68, s32 *, 0), M2C_FIELD(&D_800F7C68, s32 *, 4), *D_800FB5A4, 0xB);
        formation_targets_set(M2C_FIELD(&D_800F7C68, s32 *, 0), M2C_FIELD(&D_800F7C68, s32 *, 4), *D_800FB61C, 0);
        return;
    }
    formation_script_run(&D_800FB5D8, 0, 0xB, D_800FB618, &D_800FC250);
    formation_script_run(&D_800FB5A8, 1, 0, D_800FB614, &D_800FC230);
    formation_targets_set(M2C_FIELD(&D_800F7C68, s32 *, 0), M2C_FIELD(&D_800F7C68, s32 *, 4), *D_800FB5A4, 0xB);
    formation_targets_set_mirrored(M2C_FIELD(&D_800F7C68, s32 *, 0), M2C_FIELD(&D_800F7C68, s32 *, 4), *D_800FB61C, 0);
}
