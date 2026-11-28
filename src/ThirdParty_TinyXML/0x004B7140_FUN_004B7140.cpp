int __cdecl FUN_008E5930(int);
// FUNCTION: 0x004B7140
int FUN_004B7140(unsigned char param_1, int param_2)
{
    if (param_1 < 0x7f)
        return FUN_008E5930(param_1);
    return 1;
}
