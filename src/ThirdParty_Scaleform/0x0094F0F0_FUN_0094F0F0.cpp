// Clears three fields in the object.
// FUNCTION: 0x0094F0F0
int* __fastcall FUN_0094F0F0(int* object) {
    object[0x7d0 / 4] = 0;
    object[0x7d4 / 4] = 0;
    object[0x7f8 / 4] = 0;
    return object;
}
