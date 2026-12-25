/* task_exit - Ends the current job for good and goes back to the scheduler. */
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

/* Called by a job: end for good. Its slot becomes free (state 0) and the scheduler goes on. */
void task_exit(void)
{
    D_800F9590->state = 0;
    SET_SP(D_800F9A98);
    LOAD_FRAME();                         /* returns inside the scheduler; nothing of the job is kept */
}
