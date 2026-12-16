typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;

extern u8 D_800E6BD9, D_800E6AE8, D_800E6BD4;
extern u8 D_800E6AE0[], D_800E6AE1, D_800E6AE2;
extern u8 D_800E6AFD, D_800E6AFE, D_800E6AFF;
extern u16 D_800E6B4C;
extern volatile u16 D_800E6BAA;
extern s32 func_800B7170(s32 command, u8 *parameters);

s32 func_800A9394(s16 replaceParameters)
{
    s32 status = 0;
    u8 parameters[16];

    D_800E6BD9 = 0;
    D_800E6BAA = 0;
    parameters[0] = 0xCB;
    D_800E6BAA = 0;

    while (!func_800B7170(0xE, parameters)) {
        u32 next = D_800E6BAA + 1;
        D_800E6BAA = next;
        if ((s16)next >= 0x101) {
            status = -1;
            break;
        }
    }

    {
        u8 first = D_800E6AE8;
        u8 second = D_800E6BD4;
        D_800E6BAA = 0;
        parameters[0] = first;
        parameters[1] = second;
    }
    while (!func_800B7170(0xD, parameters)) {
        u32 next = D_800E6BAA + 1;
        D_800E6BAA = next;
        if ((s16)next >= 0x101) {
            status = -1;
            break;
        }
    }

    if (!replaceParameters) {
        while (!func_800B7170(6, D_800E6AE0)) {
            u32 next = D_800E6BAA + 1;
            D_800E6BAA = next;
            if ((s16)next >= 0x101) {
                status = -1;
                goto failed;
            }
        }
        return status;
    } else {
        u8 first = D_800E6AFD;
        u8 second = D_800E6AFE;
        u8 third = D_800E6AFF;

        D_800E6AE0[0] = first;
        D_800E6AE1 = second;
        D_800E6AE2 = third;
        while (!func_800B7170(6, D_800E6AE0)) {
            u32 next = D_800E6BAA + 1;
            D_800E6BAA = next;
            if ((s16)next >= 0x101) {
                status = -1;
                goto failed;
            }
        }
        return status;
    }

failed:
    *(u8 *)&D_800E6B4C = 0;
    return status;
}
