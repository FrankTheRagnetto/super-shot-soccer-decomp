/* keeper_chase_carrier - Makes the goalkeeper run to cut off the opponent who has the ball until he is near enough to dive at his feet, or switches to a save if the ball is kicked. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct {
    u16 flags;
    u8 unk02;
    u8 unk03;
    u8 pad04[0x8C - 0x04];
    s32 unk8C;
    s32 unk90;
    u8 pad94[0x100 - 0x94];
} Obj;

extern u32 D_800E9780[];
extern s32 D_800FC3D4;
extern s32 D_800FC3D8;

int rand_byte();
int keeper_run_speed_get();
int special_shot_family_get();
void heading_to_intercept_owner();
void keeper_run_to_spot_facing_ball();
u8 keeper_decide_reaction();
void keeper_go_and_save();
void keeper_rush_out();
void task_sleep();

void keeper_chase_carrier(Obj *arg0, u8 arg1) {
    u8 a;
    u8 b;
    u32 dist;
    s32 power;
    u8 n;
    s32 r;
    s32 t;

    dist = rand_byte() + 0x1DD;
    a = 0;
    power = keeper_run_speed_get(arg1);
    r = special_shot_family_get(arg1);
    dist = dist * dist;
    n = 0;
    if (r == 0x1E) {
        power = 0x64000;
    }
    arg0->flags |= 0x800;
    do {
        heading_to_intercept_owner(arg0, arg1);
        arg0->unk8C = D_800FC3D4;
        arg0->unk90 = D_800FC3D8;
        keeper_run_to_spot_facing_ball(arg0, arg1, 0x1B4, &a, power);
        t = n + 1;
        n = t;
        if (n > 10) {
            n = 0;
            a = 0;
        }
        if (D_800E9780[arg1] < dist) {
            goto end7;
        }
        r = keeper_decide_reaction(arg0, arg1, &b, 0);
        if (r != 6) {
            if ((u8)(r - 2) < 4) {
                keeper_go_and_save(arg0, arg1, r, b);
            } else if (r == 7) {
            end7:
                keeper_rush_out(arg0, arg1);
            }
            break;
        }
        task_sleep(1);
        t = arg0->unk02;
    } while (t == arg0->unk03);
    arg0->flags &= 0xF7FF;
}
