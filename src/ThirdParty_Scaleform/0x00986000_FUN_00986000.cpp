int FUN_00985290(int, int, int);

// FUNCTION: 0x00986000
int FUN_00986000(int param_1, int param_2, int param_3)
{
    int result = FUN_00985290(param_1, param_2, param_3);
    if (result != *(int *)(param_1 + 4))
        return result;
    return result + -1;
}
