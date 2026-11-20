extern volatile int DAT_00C4BDBC;
int FUN_00A15320();

// Lazily initializes the cached global via FUN_00A15320 on first use.
// FUNCTION: 0x00A153E0
void FUN_00A153E0()
{
    if (DAT_00C4BDBC == 0) {
        DAT_00C4BDBC = FUN_00A15320();
    }
}
