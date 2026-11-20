extern volatile int DAT_00C4BDB8;
int FUN_00A150F0();

// FUNCTION: 0x00A15180
void FUN_00A15180()
{
    if (DAT_00C4BDB8 == 0) {
        DAT_00C4BDB8 = FUN_00A150F0();
    }
}
