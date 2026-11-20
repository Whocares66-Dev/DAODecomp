extern volatile int DAT_00C4BD78;
int FUN_00A102E0();

// Lazily initializes the cached value at 0x00C4BD78 on first use.
// FUNCTION: 0x00A10ED0
void FUN_00A10ED0()
{
    if (DAT_00C4BD78 == 0) {
        DAT_00C4BD78 = FUN_00A102E0();
    }
}
