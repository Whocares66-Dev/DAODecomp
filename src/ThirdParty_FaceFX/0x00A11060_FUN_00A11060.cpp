// Lazily initializes the cached global at 0x00C4BD80 through FUN_00A10400.
extern volatile int DAT_00C4BD80;
int FUN_00A10400();

// FUNCTION: 0x00A11060
void FUN_00A11060()
{
    if (DAT_00C4BD80 == 0) {
        DAT_00C4BD80 = FUN_00A10400();
    }
}
