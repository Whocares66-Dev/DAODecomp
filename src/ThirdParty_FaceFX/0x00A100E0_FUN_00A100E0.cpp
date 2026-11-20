// Lazily creates the global cached at 0x00C4BD68 (via FUN_00A10030) on first use.
extern volatile int DAT_00C4BD68;
int FUN_00A10030();

// FUNCTION: 0x00A100E0
void FUN_00A100E0()
{
    if (DAT_00C4BD68 == 0) {
        DAT_00C4BD68 = FUN_00A10030();
    }
}
