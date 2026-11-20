// Forwards three arguments and the shared data address to FUN_009309B0.
extern int DAT_00B4A28C;
void FUN_009309B0(int a, int b, int c, int* data);

// FUNCTION: 0x00930AD0
void FUN_00930AD0(int a, int b, int c)
{
    FUN_009309B0(a, b, c, &DAT_00B4A28C);
}
