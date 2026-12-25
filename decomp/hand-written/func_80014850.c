/* task_switch_to_new - Starts a waiting job for the first time: puts the scheduler aside, switches to the job's own stack and jumps into its routine with its starting values. */
/* Hand-written assembler in the original game. This C is a reading of it that does the same thing;
   it is NOT byte-identical and is not counted among the identical pieces. A job whose routine returns goes to the address kept at D_8001484C (0x800147E4). The second half of this piece (from 0x800148C0) is the way back: scheduler's stack, state 0, frame restored. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
/* The game runs its background jobs as coroutines: each job has its own stack, and these routines jump between
   the scheduler's stack and a job's stack. Changing the stack pointer cannot be written in C, so two lines below
   are named operations, not real C: SAVE_FRAME / LOAD_FRAME push and pop the 13 saved registers
   (a1-a3, s0-s7, fp, ra: 0x34 bytes), SET_SP / GET_SP write and read the stack pointer. */
typedef struct { u16 state; u16 wait; void *sp; u8 pad[0x10]; s32 arg2, arg3; } Task;
extern Task *D_800F9590;     /* the job that is running */
extern void *D_800F9A98;     /* where the scheduler's stack was when it handed over */

/* Starts a job for the first time: runs `routine` on the job's own, still empty stack. */
void task_switch_to_new(s32 unused, s32 arg1, void (*routine)(), void *stack)
{
    SAVE_FRAME();                         /* on the scheduler's stack */
    D_800F9590->state = 0x90;             /* running */
    D_800F9A98 = GET_SP();
    SET_SP(stack);
    routine(unused, arg1, D_800F9590->arg2, D_800F9590->arg3);   /* never comes back here: see the note */
}
