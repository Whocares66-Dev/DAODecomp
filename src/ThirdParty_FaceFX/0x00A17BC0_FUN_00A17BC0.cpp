// Lazily initializes the global cache at 0x00C4BDD0 through FUN_00A17AA0.
extern volatile int DAT_00C4BDD0;
int FUN_00A17AA0();

// FUNCTION: 0x00A17BC0
void FUN_00A17BC0()
{
    if (DAT_00C4BDD0 == 0) {
        DAT_00C4BDD0 = FUN_00A17AA0();
    }
}
