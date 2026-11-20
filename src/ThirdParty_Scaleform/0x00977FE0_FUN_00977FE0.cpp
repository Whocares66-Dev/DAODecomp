struct FUN_00977FE0_Context {
    void FUN_00977F00(void* values, float* last);
    void FUN_00977FE0(float param1, float param2, float param3, float param4, float* param5);
};
// Copies the scalar arguments into a local block and forwards it.
// FUNCTION: 0x00977FE0
void FUN_00977FE0_Context::FUN_00977FE0(float param1, float param2, float param3, float param4, float* param5)
{
    float values[6];
    values[0] = param1;
    values[1] = param2;
    values[2] = param3;
    values[4] = param3;
    values[3] = param2;
    values[5] = param4;
    FUN_00977F00(values, param5);
}

