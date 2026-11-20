// Lazily initializes the global cache at 0x00C4BD54 on first use.
extern volatile int DAT_00C4BD54;
int FUN_00A0D880();

// FUNCTION: 0x00A0DB10
void FUN_00A0DB10()
{
    if (DAT_00C4BD54 == 0) {
        DAT_00C4BD54 = FUN_00A0D880();
    }
}
