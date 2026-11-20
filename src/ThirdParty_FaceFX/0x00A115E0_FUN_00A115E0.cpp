// Lazily creates the global cached at 0x00C4BD9C (via FUN_00A107F0) on first use.
extern volatile int DAT_00C4BD9C;
int FUN_00A107F0();

// FUNCTION: 0x00A115E0
void FUN_00A115E0()
{
    if (DAT_00C4BD9C == 0) {
        DAT_00C4BD9C = FUN_00A107F0();
    }
}
