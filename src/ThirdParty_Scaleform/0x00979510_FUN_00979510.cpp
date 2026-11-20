struct FourValues { int a, b, c, d; };
// Function uses a four-value record, defaulting its first value to 0x30.
// FUNCTION: 0x00979510
float __stdcall FUN_00979510(int param_1)
{
    FourValues value;
    value.a = 0x30;
    FourValues* p = *(FourValues **)(param_1 + 0x10);
    if (p != 0)
        value = *(FourValues *)((char *)p + 0x10);
    return (float)value.a * 0.6666666666666666;
}
