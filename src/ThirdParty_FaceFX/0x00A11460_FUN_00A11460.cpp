// Lazily creates the cached FaceFX link function on first use.
extern volatile int DAT_00C4BD94;
int FUN_00A106D0();

// FUNCTION: 0x00A11460
void FUN_00A11460()
{
    if (DAT_00C4BD94 == 0) {
        DAT_00C4BD94 = FUN_00A106D0();
    }
}
