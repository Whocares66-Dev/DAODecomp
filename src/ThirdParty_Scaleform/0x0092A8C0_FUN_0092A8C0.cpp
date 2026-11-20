// Function reads a signed 16-bit value at +0x138 and scales it by 1/10.
// FUNCTION: 0x0092A8C0
float __fastcall FUN_0092A8C0(void* param_1)
{
    return (float)*(short*)((char*)param_1 + 0x138) / 10.0f;
}
