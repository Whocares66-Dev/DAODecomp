// Returns whether bit 0 at +0x2A is set and the value at +0x20 equals 3.
// FUNCTION: 0x009909F0
int __fastcall FUN_009909F0(unsigned char* param_1)
{
    int result = 1;
    if ((param_1[0x2a] & 1) == 0 || *(int*)(param_1 + 0x20) != 3)
        result = 0;
    return result;
}
