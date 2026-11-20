// Forwards a cubic interpolation across four float inputs.
// FUNCTION: 0x009445E0
float FUN_009445E0(float param_1, float param_2, float param_3, float param_4)
{
    param_1 = param_4 * (param_2 - param_1) + param_1;
    param_2 = (param_3 - param_2) * param_4 + param_2;
    return param_1 + (param_2 - param_1) * param_4;
}
