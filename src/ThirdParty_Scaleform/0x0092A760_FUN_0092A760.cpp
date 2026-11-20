// Reads byte +0x130 and scales it by 1/16.
// FUNCTION: 0x0092A760
float __fastcall FUN_0092A760(unsigned char* param_1)
{
    return param_1[0x130] * 0.0625;
}
