// Lazily initializes the global cache at 0x00C4BD7C via FUN_00A10370.
extern volatile int DAT_00C4BD7C;
int FUN_00A10370();

// FUNCTION: 0x00A10F90
void FUN_00A10F90()
{
    if (DAT_00C4BD7C == 0) {
        DAT_00C4BD7C = FUN_00A10370();
    }
}
