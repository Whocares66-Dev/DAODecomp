int __cdecl FUN_008E5652(int);

// FUNCTION: 0x004B7120
int __cdecl FUN_004B7120(unsigned char param_1, int param_2)
{
    if (param_1 < 0x7f)
        return FUN_008E5652(param_1);
    return 1;
}