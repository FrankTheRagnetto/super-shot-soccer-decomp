/* control_resume_with_keepers - Turns human control back on: everyone else to the computer, both goalkeepers in keeper mode, controlled players re-marked. */
typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u16 flags; u8 a; u8 st; char pad[0xFC]; } P;
extern P D_800F7D28[];
extern u8 D_8010284C;
void outfield_to_computer(void);
void control_mark_both(void);
void control_resume_with_keepers(void) {
    D_8010284C = 1;
    outfield_to_computer();
    D_800F7D28[0].st = 4;
    D_800F7D28[11].st = 4;
    control_mark_both();
}
