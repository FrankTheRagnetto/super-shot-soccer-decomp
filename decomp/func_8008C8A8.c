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

void archive_entry_info_get();
void archive_offset_to_cdpos();
int cd_seek_wait();
int cd_read_sectors_wait();
void mem_copy();

s32 archive_read_entry_to(u16 arg0, u8 *arg1, u32 arg2) {
    CdLoc loc;
    u8 buf[24];
    s32 size;
    s32 t;
    s32 n;

    D_80104F98 = 1;
    while (1) {
        archive_entry_info_get(&loc, arg0);
        archive_offset_to_cdpos(loc.pos, loc.size, buf);
        size = loc.size;
        if (cd_seek_wait(buf) == -1) {
            continue;
        }
        t = (size + 0x7FF) & ~0x7FF;
        if (t <= arg2) {
            if (cd_read_sectors_wait(t / 0x800, arg1) == -1) {
                continue;
            }
            break;
        }
        if (size > 0x800) {
            n = size / 0x800;
            if (cd_read_sectors_wait(n, arg1) == -1) {
                continue;
            }
            n <<= 11;
            arg1 += n;
            loc.pos += n;
            archive_offset_to_cdpos(loc.pos, loc.size, buf);
            size -= n;
        }
        if (size > 0) {
            if (cd_seek_wait(buf) == -1) {
                continue;
            }
            if (cd_read_sectors_wait(1, D_80104798) == -1) {
                continue;
            }
            n = size >> 11;
            mem_copy(D_80104798, arg1, size - (n << 11));
        }
        break;
    }
    D_80104F98 = 0;
    return (loc.size + 3) & ~3;
}
