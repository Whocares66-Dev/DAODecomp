// Stand-in: a holder of a pointer at +0 and a flag at +4; returns the pointer
// offset by 0x6c or 0x10 depending on the flag, or null when the pointer is null.
struct Holder09333B0 {
    char* ptr;          // +0x00
    unsigned char flag; // +0x04
    char* GetOffset();
};

// FUNCTION: 0x009333B0
char* Holder09333B0::GetOffset() {
    if (flag != 0) {
        if (ptr != 0) {
            return ptr + 0x10;
        }
    } else if (ptr != 0) {
        return ptr + 0x6c;
    }
    return 0;
}
