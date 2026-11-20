extern const char DAT_00B51940[];
void FUN_0094F110(char* buffer, const char* message);

// FUNCTION: 0x009B6520
bool __fastcall FUN_009B6520(int param_1)
{
    if (*(int*)(param_1 + 0x44) >= 0xff) {
        FUN_0094F110((char*)(*(int*)(param_1 + 0x30) + 0x14), DAT_00B51940);
        return true;
    }
    return false;
}
