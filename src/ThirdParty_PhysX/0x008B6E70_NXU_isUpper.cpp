namespace NXU {
bool __fastcall isUpper(char value);
}
// FUNCTION: 0x008B6E70
bool __fastcall NXU::isUpper(char value) {
    bool result = false;
    unsigned char offset = (unsigned char)(value - 'A');
    if (offset <= 25) result = true;
    return result;
}
