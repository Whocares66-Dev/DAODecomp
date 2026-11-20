// Lazily initializes the global cache at 0x00C4BDDC via FUN_00A18400 on first use.
extern volatile int DAT_00C4BDDC;
int FUN_00A18400();

// FUNCTION: 0x00A18490
void FUN_00A18490()
{
    if (DAT_00C4BDDC == 0) {
        DAT_00C4BDDC = FUN_00A18400();
    }
}
