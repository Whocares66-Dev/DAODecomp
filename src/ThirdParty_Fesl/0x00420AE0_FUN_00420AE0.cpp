// FUNCTION: 0x00420AE0
int __stdcall FUN_00420AE0(void* param_1, char param_2, int param_3)
{
    int value = *(int*)((char*)param_1 + 0x1c);
    if (value == 0 && param_2 != 0)
        value = 0x40000000;
    return value;
}
