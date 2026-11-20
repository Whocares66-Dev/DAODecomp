// Tests whether the first byte is 3 or 4.
// FUNCTION: 0x0092FA40
int __fastcall FUN_0092FA40(const unsigned char* value) {
    if (*value != 3 && *value != 4) return 0;
    return 1;
}
