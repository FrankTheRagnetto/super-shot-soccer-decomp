/* cd_load_queue_pop - Removes the first entry from the CD job's background file-load queue (files to read from the disc, some sent straight to video memory). (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 a; u16 b; s32 c; s32 d; } E;
extern u8 D_80104788; extern E D_80107190[];
void cd_load_queue_pop(void) {
    s32 i;
    if (--D_80104788 != 0) {
        for (i = 0; i < D_80104788; i++) {
            D_80107190[i].b = D_80107190[i + 1].b;
            D_80107190[i].a = D_80107190[i + 1].a;
            D_80107190[i].c = D_80107190[i + 1].c;
            D_80107190[i].d = D_80107190[i + 1].d;
        }
    } else {
        D_80107190[0].a = 0;
        D_80107190[0].b = 0;
    }
}
