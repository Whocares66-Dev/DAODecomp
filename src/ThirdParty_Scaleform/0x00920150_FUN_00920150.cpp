struct Rec { int unk0; int value; int unk8; int unkC; };
// Finds the lower bound of the key in an array of records.
// FUNCTION: 0x00920150
int FUN_00920150(int* param_1, int param_2)
{
    int i = 0;
    int n = param_1[1];
    if (0 < n) {
        do {
            int half = n >> 1;
            if (((Rec*)param_1[0])[half + i].value - *(int*)((char*)param_2 + 4) < 0) {
                i = half + i + 1;
                n += -1 - half;
            } else n = half;
        } while (0 < n);
    }
    return i;
}
