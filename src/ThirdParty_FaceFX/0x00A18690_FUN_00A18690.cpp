// Lazily initializes the cached current-time node through FUN_00A185D0.
extern volatile int DAT_00C4BDE0;
int FUN_00A185D0();

// FUNCTION: 0x00A18690
void FUN_00A18690()
{
    if (DAT_00C4BDE0 == 0) {
        DAT_00C4BDE0 = FUN_00A185D0();
    }
}
