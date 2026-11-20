struct Chain { Chain* FUN_00A0E3C0(int value); };
// Forwards four successive offsets through the returned chain object.
// FUNCTION: 0x00A1C510
void FUN_00A1C510(Chain* first, int value) {
    first->FUN_00A0E3C0(value)->FUN_00A0E3C0(value + 4)->FUN_00A0E3C0(value + 8)->FUN_00A0E3C0(value + 12);
}
