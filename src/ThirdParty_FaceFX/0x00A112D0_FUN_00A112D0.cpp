// FUNCTION: 0x00A112D0
// Lazily initializes the global cache via FUN_00A105B0 on first use.
extern volatile int DAT_00C4BD8C;
int FUN_00A105B0();

void FUN_00A112D0()
{
    if (DAT_00C4BD8C == 0) {
        DAT_00C4BD8C = FUN_00A105B0();
    }
}
