// Lazily initializes the cached FaceFX link function on first use.
extern volatile int DAT_00C4BD6C;
int FUN_00A10120();

// FUNCTION: 0x00A10D20
void FUN_00A10D20()
{
    if (DAT_00C4BD6C == 0) {
        DAT_00C4BD6C = FUN_00A10120();
    }
}
