extern volatile int DAT_00C4BDAC;
int FUN_00A13CE0();

// FUNCTION: 0x00A13D70
void FUN_00A13D70()
{
    if (DAT_00C4BDAC == 0) {
        DAT_00C4BDAC = FUN_00A13CE0();
    }
}
