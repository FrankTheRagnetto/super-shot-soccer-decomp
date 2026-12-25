/* task_sleep - Pauses the current job for a given number of frames and lets the other jobs run; the most used routine of the game (660 calls). */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces.  */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
/* The game runs its background jobs as coroutines: each job has its own stack, and these routines jump between
   the scheduler's stack and a job's stack. Changing the stack pointer cannot be written in C, so two lines below
   are named operations, not real C: SAVE_FRAME / LOAD_FRAME push and pop the 13 saved registers
   (a1-a3, s0-s7, fp, ra: 0x34 bytes), SET_SP / GET_SP write and read the stack pointer. */
typedef struct { u16 state; u16 wait; void *sp; u8 pad[0x10]; s32 arg2, arg3; } Task;
extern Task *D_800F9590;     /* the job that is running */
extern void *D_800F9A98;     /* where the scheduler's stack was when it handed over */

/* Called by a job: sleep for `frames` frames and let the others run. Returns (to the job) when it is woken. */
void task_sleep(s32 frames)
{
    SAVE_FRAME();                         /* on the job's own stack */
    D_800F9590->sp = GET_SP();
    SET_SP(D_800F9A98);
    D_800F9590->wait = frames;
    D_800F9590->state = 0x80;             /* sleeping */
    LOAD_FRAME();                         /* the scheduler's registers: returns inside the scheduler */
}
