// Lazily creates the global cached at 0x00C4BD58 (via FUN_00A0D1A0) on first use.
extern volatile int DAT_00C4BD58;
int FUN_00A0D1A0();

// FUNCTION: 0x00A0D230
void FUN_00A0D230()
{
    if (DAT_00C4BD58 == 0) {
        DAT_00C4BD58 = FUN_00A0D1A0();
    }
}
