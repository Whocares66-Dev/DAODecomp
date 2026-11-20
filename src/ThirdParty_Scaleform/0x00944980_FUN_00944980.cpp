struct FUN_00944980_context {
    void FUN_00944980(unsigned short value);
};

// Stores the 16-bit argument at +0xA only when the first dword is zero.
// FUNCTION: 0x00944980
void FUN_00944980_context::FUN_00944980(unsigned short value) {
    if (*(int*)this == 0)
        *(unsigned short*)((char*)this + 10) = value;
}
