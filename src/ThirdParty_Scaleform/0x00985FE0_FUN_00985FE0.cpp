void FUN_00985200(int a, int b, int c, int d);
// Forwards three arguments plus the field at +4 of the first argument.
// FUNCTION: 0x00985FE0
void FUN_00985FE0(int a, int b, int c) {
    FUN_00985200(a, *(int*)(a + 4), b, c);
}
