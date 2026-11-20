// Checks whether the pointed-to byte is 'A' or 'C'.
// FUNCTION: 0x00944420
int __fastcall FUN_00944420(const char* value) {
    if (*value != 'A' && *value != 'C') {
        return 0;
    }
    return 1;
}
