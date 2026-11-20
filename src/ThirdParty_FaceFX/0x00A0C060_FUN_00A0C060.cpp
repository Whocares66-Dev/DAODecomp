extern volatile int DAT_00C4BD50;
int FUN_00A0B8A0();

// Lazily initializes the cached FaceFX global.
// FUNCTION: 0x00A0C060
void FUN_00A0C060()
{
    if (DAT_00C4BD50 == 0) {
        DAT_00C4BD50 = FUN_00A0B8A0();
    }
}
