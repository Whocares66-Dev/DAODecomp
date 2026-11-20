// Lazily creates the global cached at 0x00C4BDCC via FUN_00A178D0 on first use.
extern volatile int DAT_00C4BDCC;
int FUN_00A178D0();

// FUNCTION: 0x00A17960
void FUN_00A17960()
{
    if (DAT_00C4BDCC == 0) {
        DAT_00C4BDCC = FUN_00A178D0();
    }
}
