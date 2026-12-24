/* exec_program - Loads another PlayStation program from the disc and jumps into it, ending the main game program. */

typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
struct EXEC
{
  u32 pc0;
  u32 gp0;
  u32 t_addr;
  u32 t_size;
  u32 d_addr;
  u32 d_size;
  u32 b_addr;
  u32 b_size;
  u32 s_addr;
  u32 s_size;
  u32 sp;
  u32 fp;
  u32 gp;
  u32 ret;
  u32 base;
};
struct XF_HDR
{
  char key[8];
  u32 text;
  u32 data;
  struct EXEC exec;
};
extern struct XF_HDR *D_80104778;
s32 exe_load_from_disc(void);
void sound_shutdown(void);
s32 ResetGraph_v5(s32);
void StopCallback(void);
s32 EnterCriticalSection(void);
s32 Exec(struct EXEC *, s32, char **);
void CdFlush(void);
s32 VSync_v3(s32);
void exec_program(void)
{
  if (exe_load_from_disc() == 0)
  {
    sound_shutdown();
    ResetGraph_v5(3);
    StopCallback();
    D_80104778->exec.s_addr = 0x801F5400;
 do { (&D_80104778->exec)->s_size = 0; } while (0);
    EnterCriticalSection();
 dummy_label_154848: ;
    Exec(&D_80104778->exec, 0, 0);
    CdFlush();
    VSync_v3(3);
  }
}
