#include "m2c_macros.h"
typedef unsigned char u8;
typedef struct { char pad[0x18]; int x; } O;
void func_800500F4(void *, u8);
void func_8002E960(u8);
/* own body matches 27/27; target span (39 words) also holds func_8004F564, written below */
void func_8004F564(void *o, u8 id) {
    func_800500F4(o, id);
    func_8002E960(id);
}
