// Sets a flag for an index and forwards its associated values.
struct FUN_009B3D10_object {
    void FUN_009B3D10(int index, int value, int extra);
    void FUN_009B3B70(int index, int value, int zero, int five, int extra);
};

__forceinline void SetFlag(unsigned char* flags, int byteIndex, int index) {
    flags[byteIndex + 0x65c] |= (unsigned char)(1 << (index - (byteIndex << 3)));
}

// FUNCTION: 0x009B3D10
void FUN_009B3D10_object::FUN_009B3D10(int index, int value, int extra) {
    if ((unsigned)index <= 0xe4) {
        SetFlag((unsigned char*)this, index >> 3, index);
        ((FUN_009B3D10_object*)((char*)this + 0x10))->FUN_009B3B70(index, value, 0, 5, extra);
    }
}


