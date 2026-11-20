extern volatile int DAT_00C4BDC8;
int FUN_00A17230();

// Lazily creates the cached FaceFX animation curve value on first use.
// FUNCTION: 0x00A172C0
void FUN_00A172C0()
{
    if (DAT_00C4BDC8 == 0) {
        DAT_00C4BDC8 = FUN_00A17230();
    }
}
