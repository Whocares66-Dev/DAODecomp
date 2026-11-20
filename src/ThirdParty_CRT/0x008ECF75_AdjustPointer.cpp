// FUNCTION: 0x008ECF75
int __AdjustPointer(int param_1, int* param_2)
{
    int result = *param_2 + param_1;
    if (param_2[1] >= 0)
        result += *(int*)(*(int*)(param_2[1] + param_1) + param_2[2]) + param_2[1];
    return result;
}
