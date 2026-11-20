struct FUN_0090F830_this {
    void FUN_0090F830(int* value);
};
struct GFxTextFormat {
    char pad14[0x14];
    FUN_0090F830_this inner;
    char pad28[0x16];
    void FUN_009A0260(int* value);
};

// Sets the embedded object's value, then marks the format flag at +0x2a.
// FUNCTION: 0x009A0260
void GFxTextFormat::FUN_009A0260(int* value) {
    inner.FUN_0090F830(value);
    *(unsigned short*)((char*)this + 0x2a) |= 0x100;
}
