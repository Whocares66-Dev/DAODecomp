// Lazily initializes the cached FaceFX graph-node-link value on first use.
extern volatile int DAT_00C4BDA8;
int FUN_00A13220();

// FUNCTION: 0x00A132B0
void FUN_00A132B0()
{
    if (DAT_00C4BDA8 == 0) {
        DAT_00C4BDA8 = FUN_00A13220();
    }
}
