/* point_goal_area_code - Tells where a point is compared with the pitch and the goals: on the pitch, out at a side, behind a goal line, inside a goal, over its top or beside its posts. (name and description are a best reading, not yet confirmed) */
typedef int s32;
typedef unsigned short u16;
u16 point_box_region(s32, s32, s32, s32, s32, s32);

s32 point_goal_area_code(s32 arg0, s32 arg1, s32 arg2) {
    s32 r;

    r = point_box_region(arg0, arg1, 0xFE400000, 0x1C00000, 0xFEDB50A4, 0x124AF5C);
    if (r != 0) {
        switch (r) {
        case 2:
            r = 1;
            break;
        case 4:
            if (arg2 > 0x162FC8) {
                r = 4;
                break;
            }
            r = point_box_region(arg0, arg1, 0xFE30A3DF, 0xFE3CED8A, 0xFFE17360, 0x1E8CA0);
            switch (r) {
            case 0:
                r = 12;
                break;
            case 3:
                if (arg1 > -0x21E098) {
                    r = (arg2 > 0x12F1A9) ? 10 : 7;
                } else {
                    r = 4;
                }
                break;
            case 5:
                r = (arg2 > 0x12F1A9) ? 10 : 12;
                break;
            case 8:
                if (arg1 <= 0x21E097) {
                    r = (arg2 > 0x12F1A9) ? 10 : 8;
                } else {
                    r = 4;
                }
                break;
            case 1:
            case 2:
            case 4:
            case 6:
            case 7:
                r = 4;
                break;
            }
            break;
        case 1:
        case 6:
            r = 4;
            break;
        case 5:
            if (arg2 > 0x162FC8) {
                r = 3;
                break;
            }
            r = point_box_region(arg0, arg1, 0x1C31267, 0x1CF5C30, 0xFFE17360, 0x1E8CA0);
            switch (r) {
            case 0:
                r = 11;
                break;
            case 1:
                if (arg1 > -0x21E0A7) {
                    r = (arg2 > 0x12F1A9) ? 9 : 5;
                } else {
                    r = 3;
                }
                break;
            case 4:
                r = (arg2 > 0x12F1A9) ? 9 : 11;
                break;
            case 6:
                if (arg1 <= 0x21E0A6) {
                    r = (arg2 > 0x12F1A9) ? 9 : 6;
                } else {
                    r = 3;
                }
                break;
            case 2:
            case 3:
            case 5:
            case 7:
            case 8:
                r = 3;
                break;
            }
            break;
        case 3:
        case 8:
            r = 3;
            break;
        case 7:
            r = 2;
            break;
        }
    }
    return r;
}
