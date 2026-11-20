// Lazily creates the global cached at 0x00C4BDB0 (via FUN_00A13DB0) on first use.
extern volatile int DAT_00C4BDB0;
int FUN_00A13DB0();

// FUNCTION: 0x00A14710
void FUN_00A14710()
{
    if (DAT_00C4BDB0 == 0) {
        DAT_00C4BDB0 = FUN_00A13DB0();
    }
}
