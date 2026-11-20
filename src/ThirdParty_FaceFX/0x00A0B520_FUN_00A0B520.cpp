// Lazily initializes the global cache at 0x00C4BD44 on first use.
extern volatile int DAT_00C4BD44;
int FUN_00A0B410();

// FUNCTION: 0x00A0B520
void FUN_00A0B520()
{
    if (DAT_00C4BD44 == 0) {
        DAT_00C4BD44 = FUN_00A0B410();
    }
}
