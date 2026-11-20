void FUN_00991630(void* a, int b, int c, int d);

// Forwards three arguments and the value at +4 of the first argument.
// FUNCTION: 0x00991AE0
void FUN_00991AE0(void* param_1, int param_2, int param_3)
{
    FUN_00991630(param_1, *(int*)((char*)param_1 + 4), param_2, param_3);
}
