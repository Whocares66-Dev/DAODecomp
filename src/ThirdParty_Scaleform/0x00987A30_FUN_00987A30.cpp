struct FUN_00987A30_Object { int pad0[5]; int unk14; int* Get(int* result, int key, int* distance); };
extern char DAT_00C3FB72;
int FUN_00985FE0(int a, int b, int c);
// FUNCTION: 0x00987A30
int* FUN_00987A30_Object::Get(int* result, int key, int* distance) {
    int index = FUN_00985FE0((int)&unk14, (int)&key, (int)&DAT_00C3FB72);
    if (index != -1) {
        if (distance) {
            int* entries = (int*)&unk14;
            int item = ((int*)*entries)[index];
            *distance = key - *(int*)(item + 0x1c);
        }
        result[0] = (int)&unk14;
        result[1] = index;
        return result;
    }
    result[0] = 0;
    result[1] = -1;
    return result;
}
