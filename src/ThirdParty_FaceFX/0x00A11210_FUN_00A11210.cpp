// Lazily creates the global cached at 0x00C4BD88 via FUN_00A10520 on first use.
extern volatile int DAT_00C4BD88;
int FUN_00A10520();

// FUNCTION: 0x00A11210
void FUN_00A11210()
{
    if (DAT_00C4BD88 == 0) {
        DAT_00C4BD88 = FUN_00A10520();
    }
}
