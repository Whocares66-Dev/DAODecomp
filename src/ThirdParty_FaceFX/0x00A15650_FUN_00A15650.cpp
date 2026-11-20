// Lazily initializes the cached FaceFX target on first use.
extern volatile int DAT_00C4BDC0;
int FUN_00A15510();

// FUNCTION: 0x00A15650
void FUN_00A15650()
{
    if (DAT_00C4BDC0 == 0) {
        DAT_00C4BDC0 = FUN_00A15510();
    }
}
