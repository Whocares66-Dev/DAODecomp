struct FUN_0092AB70_Data {
    unsigned char pad00[0x10];
    unsigned char byte10;
    unsigned char byte11;
    unsigned char byte12;
    unsigned char byte13;
    unsigned char byte14;
    unsigned char byte15;
    unsigned char byte16;
    unsigned char byte17;
    unsigned short word18;
    unsigned short word1A;
    unsigned short word1C;
    unsigned short word1E;
    unsigned int dword20;
};

struct FUN_0092AB70_Object {
    unsigned char pad00[0x10];
    unsigned char byte10;
    unsigned char byte11;
    unsigned char byte12;
    unsigned char byte13;
    unsigned char byte14;
    unsigned char byte15;
    unsigned char byte16;
    unsigned char byte17;
    unsigned short word18;
    unsigned short word1A;
    unsigned short word1C;
    unsigned short word1E;
    unsigned int dword20;
    FUN_0092AB70_Object& Copy(const FUN_0092AB70_Data& other);
};

// Copies the fixed-size payload beginning at offset 0x10.
// FUNCTION: 0x0092AB70
FUN_0092AB70_Object& FUN_0092AB70_Object::Copy(const FUN_0092AB70_Data& other) {
    byte10 = other.byte10;
    byte11 = other.byte11;
    byte12 = other.byte12;
    byte13 = other.byte13;
    byte14 = other.byte14;
    byte15 = other.byte15;
    byte16 = other.byte16;
    byte17 = other.byte17;
    word18 = other.word18;
    word1A = other.word1A;
    word1C = other.word1C;
    word1E = other.word1E;
    dword20 = other.dword20;
    return *this;
}

