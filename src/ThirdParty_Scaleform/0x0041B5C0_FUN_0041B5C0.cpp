int* FUN_0041B560(int* param1, int param2, int param3, int param4, int param5, int param6);
// Forwards buffer initialization to FUN_0041B560 when its optional pointer is null.
// FUNCTION: 0x0041B5C0
int* FUN_0041B5C0(int param1, int* param2, int param3, int param4, int param5, int param6, int param7)
{
    if (param4 == 0) {
        *param2 = 0;
        return param2 + 2;
    }
    if (param1 == 0)
        return FUN_0041B560(param2, param3, param4, param5, param6, param7);
    *(int**)((char*)param1 + 8) = param2;
    *(int*)((char*)param1 + 12) = param3;
    param2[1] = 0xcccccccc;
    *(int*)((char*)param2 + param3 + 8) = 0xcccccccc;
    return param2 + 2;
}

