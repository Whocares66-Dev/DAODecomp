// Lazily initializes the cached FaceFX value at 0x00C4BD84.
extern volatile int DAT_00C4BD84;
int FUN_00A10490();

// FUNCTION: 0x00A11130
void FUN_00A11130()
{
    if (DAT_00C4BD84 == 0) {
        DAT_00C4BD84 = FUN_00A10490();
    }
}
