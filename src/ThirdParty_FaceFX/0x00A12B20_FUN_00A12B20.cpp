// Lazily creates the global cache at 0x00C4BDA0 via FUN_00A12A70 on first use.
extern volatile int DAT_00C4BDA0;
int FUN_00A12A70();

// FUNCTION: 0x00A12B20
void FUN_00A12B20()
{
    if (DAT_00C4BDA0 == 0) {
        DAT_00C4BDA0 = FUN_00A12A70();
    }
}
