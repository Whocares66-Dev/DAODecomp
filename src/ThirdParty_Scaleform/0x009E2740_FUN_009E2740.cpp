// Comparison for a two-word key: param2 is lexicographically less than param1.
// FUNCTION: 0x009E2740
bool FUN_009E2740(unsigned* param_1, unsigned* param_2)
{
    if (param_2[1] == param_1[1])
        return param_2[0] < param_1[0];
    return param_2[1] < param_1[1];
}
