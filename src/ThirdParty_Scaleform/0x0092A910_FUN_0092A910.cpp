// Function reads a signed 16-bit value at +0x13A and scales it by 1/20.
// FUNCTION: 0x0092A910
float __fastcall FUN_0092A910(void* param_1)
{
    return (float)*(short*)((char*)param_1 + 0x13A) / 20.0f;
}
