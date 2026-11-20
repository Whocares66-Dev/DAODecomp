// Lazily creates the global cached at 0x00C4BDA4 via FUN_00A12DC0 on first use.
extern volatile int DAT_00C4BDA4;
int FUN_00A12DC0();

// FUNCTION: 0x00A12E70
void FUN_00A12E70()
{
    if (DAT_00C4BDA4 == 0) {
        DAT_00C4BDA4 = FUN_00A12DC0();
    }
}
