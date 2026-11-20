// Lazily initializes the FaceFX corrective link function cache.
extern volatile int DAT_00C4BD98;
int FUN_00A10760();

// FUNCTION: 0x00A11520
void FUN_00A11520()
{
    if (DAT_00C4BD98 == 0) {
        DAT_00C4BD98 = FUN_00A10760();
    }
}
