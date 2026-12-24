/* control_resume - Unused leftover: would turn human control back on like control_resume_with_keepers but without resetting the goalkeepers. */
typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u16 flags; u8 a; u8 st; char pad[0xFC]; } P;
extern u8 D_8010284C;
void outfield_to_computer(void);
void control_mark_both(void);
void control_resume(void) {
    D_8010284C = 1;
    outfield_to_computer();
    control_mark_both();
}
