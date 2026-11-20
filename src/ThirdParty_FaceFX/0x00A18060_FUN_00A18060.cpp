// Lazily creates the global cached at 0x00C4BDD8 via FUN_00A17FD0 on first use.
extern volatile int DAT_00C4BDD8;
int FUN_00A17FD0();

// FUNCTION: 0x00A18060
void FUN_00A18060()
{
    if (DAT_00C4BDD8 == 0) {
        DAT_00C4BDD8 = FUN_00A17FD0();
    }
}
