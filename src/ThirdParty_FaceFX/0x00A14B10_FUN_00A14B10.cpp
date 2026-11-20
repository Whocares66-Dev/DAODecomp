// Lazily creates the global cache at 0x00C4BDB4 on first use.
extern volatile int DAT_00C4BDB4;
int FUN_00A14A50();

// FUNCTION: 0x00A14B10
void FUN_00A14B10()
{
    if (DAT_00C4BDB4 == 0) {
        DAT_00C4BDB4 = FUN_00A14A50();
    }
}
