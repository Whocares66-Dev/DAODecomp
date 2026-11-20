struct GLock { void Lock(); void Unlock(); };
extern GLock DAT_00c1d9a0;
struct Unknown { void FUN_0041B400(int*, int, int, int, int, int); };
extern Unknown* DAT_00c1d998;
void FUN_0041B1D0();
// FUNCTION: 0x0041B560
int* FUN_0041B560(int* param1, int param2, int param3, int param4, int param5, int param6)
{
    DAT_00c1d9a0.Lock();
    if (DAT_00c1d998 == 0)
        FUN_0041B1D0();
    DAT_00c1d998->FUN_0041B400(param1, param2, param3, param4, param5, param6);
    DAT_00c1d9a0.Unlock();
    return param1 + 2;
}
