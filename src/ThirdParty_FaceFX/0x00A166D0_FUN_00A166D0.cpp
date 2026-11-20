// Lazily creates the global cached at 0x00C4BDC4 via FUN_00A16310 on first use.
extern volatile int DAT_00C4BDC4;
int FUN_00A16310();

// FUNCTION: 0x00A166D0
void FUN_00A166D0()
{
    if (DAT_00C4BDC4 == 0) {
        DAT_00C4BDC4 = FUN_00A16310();
    }
}
