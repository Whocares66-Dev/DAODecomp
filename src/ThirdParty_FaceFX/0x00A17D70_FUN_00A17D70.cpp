extern volatile int DAT_00C4BDD4;
int FUN_00A17CB0();

// Lazily initializes the global cache at 0x00C4BDD4 via FUN_00A17CB0.
// FUNCTION: 0x00A17D70
void FUN_00A17D70()
{
    if (DAT_00C4BDD4 == 0) {
        DAT_00C4BDD4 = FUN_00A17CB0();
    }
}
