// Forwards three values and a field from the first pointer to FUN_009916E0.
void FUN_009916E0(int* first, int field, int second, int third);

// FUNCTION: 0x00991B00
void FUN_00991B00(int* first, int second, int third)
{
    FUN_009916E0(first, first[1], second, third);
}
