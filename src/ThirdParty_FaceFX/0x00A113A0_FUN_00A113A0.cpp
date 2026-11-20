// Lazily creates the global cached at 0x00C4BD90 via FUN_00A10640 on first use.
extern volatile int DAT_00C4BD90;
int FUN_00A10640();

// FUNCTION: 0x00A113A0
void FUN_00A113A0()
{
    if (DAT_00C4BD90 == 0) {
        DAT_00C4BD90 = FUN_00A10640();
    }
}
