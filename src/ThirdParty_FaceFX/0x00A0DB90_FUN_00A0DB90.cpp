// Calls the callback at offset 0x14 when present, otherwise returns zero.
// FUNCTION: 0x00A0DB90
int __fastcall FUN_00A0DB90(int* object) {
    int (__cdecl *callback)() = (int (__cdecl *)())object[5];
    if (callback) return callback();
    return 0;
}
