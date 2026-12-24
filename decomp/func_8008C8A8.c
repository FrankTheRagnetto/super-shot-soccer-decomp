/* archive_read_entry_to - Reads one numbered file out of the game's big data file into memory, taking care not to write past the space available, and gives back its size. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct {
    s32 pos;
    s32 size;
} CdLoc;

extern s32 D_80104F98;
extern u8 D_80104798[];

void func_8008CD04();
void func_8008CD70();
int func_8008CBCC();
int func_8008CCAC();
void func_80074D6C();

s32 func_8008C8A8(u16 arg0, u8 *arg1, u32 arg2) {
    CdLoc loc;
    u8 buf[24];
    s32 size;
    s32 t;
    s32 n;

    D_80104F98 = 1;
    while (1) {
        func_8008CD04(&loc, arg0);
        func_8008CD70(loc.pos, loc.size, buf);
        size = loc.size;
        if (func_8008CBCC(buf) == -1) {
            continue;
        }
        t = (size + 0x7FF) & ~0x7FF;
        if (t <= arg2) {
            if (func_8008CCAC(t / 0x800, arg1) == -1) {
                continue;
            }
            break;
        }
        if (size > 0x800) {
            n = size / 0x800;
            if (func_8008CCAC(n, arg1) == -1) {
                continue;
            }
            n <<= 11;
            arg1 += n;
            loc.pos += n;
            func_8008CD70(loc.pos, loc.size, buf);
            size -= n;
        }
        if (size > 0) {
            if (func_8008CBCC(buf) == -1) {
                continue;
            }
            if (func_8008CCAC(1, D_80104798) == -1) {
                continue;
            }
            n = size >> 11;
            func_80074D6C(D_80104798, arg1, size - (n << 11));
        }
        break;
    }
    D_80104F98 = 0;
    return (loc.size + 3) & ~3;
}
