/* cd_load_queue_contains - Tells whether a given disc file is still waiting in the CD job's background loading queue (-1 yes, 0 no); nothing in the game uses it. */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32;

typedef struct { u8 a; u8 b; u8 c; } Rgb3;
typedef struct { u8 flag; u8 pad; u16 id; s32 w4; s32 w8; } Slot;

extern u8 D_8010477E;
extern Rgb3 D_80107160[];
extern u8 D_80104788;
extern Slot D_80107190[];
int task_sleep();

void music_queue_pop(void) {
    s32 i;

    D_8010477E--;
    if (D_8010477E != 0) {
        for (i = 0; i < D_8010477E; i++) {
            D_80107160[i].a = D_80107160[i + 1].a;
            D_80107160[i].b = D_80107160[i + 1].b;
            D_80107160[i].c = D_80107160[i + 1].c;
        }
    }
}

void cd_load_queue_push_file(u16 id, s32 a, s32 b) {
    while (D_80104788 >= 15) {
        task_sleep(1);
    }
    D_80107190[D_80104788].id = id;
    D_80107190[D_80104788].flag = 0;
    D_80107190[D_80104788].w4 = a;
    D_80107190[D_80104788].w8 = b;
    D_80104788++;
}

s32 cd_load_queue_contains(u16 id) {
    s32 i;

    if (D_80104788 != 0) {
        for (i = 0; i < D_80104788; i++) {
            if (id == D_80107190[i].id) {
                return -1;
            }
        }
    }
    return 0;
}

void cd_load_queue_push_picture(u16 id) {
    while (D_80104788 >= 15) {
        task_sleep(1);
    }
    D_80107190[D_80104788].id = id;
    D_80107190[D_80104788].flag = 1;
    D_80104788++;
}
