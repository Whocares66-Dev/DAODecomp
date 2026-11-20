struct FESL { static void Free(void* p, unsigned tag, unsigned value); };
void FUN_00A1E150(void* p, int value);
// FUNCTION: 0x00A1E240
void FUN_00A1E240(unsigned* param_1)
{
    FUN_00A1E150(param_1, -1);
    FESL::Free(param_1, 0x70666c74, *param_1);
}
