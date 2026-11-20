// Candidate for 0x009223C0 FUN_009223C0.

struct FUN_009223C0_Data {
    unsigned int value0;
    unsigned int value4;
    unsigned int value8;
    unsigned char valueC;
    FUN_009223C0_Data& operator=(const FUN_009223C0_Data& other);
};

// FUNCTION: 0x009223C0
FUN_009223C0_Data& FUN_009223C0_Data::operator=(const FUN_009223C0_Data& other) {
    value0 = other.value0;
    value4 = other.value4;
    value8 = other.value8;
    valueC = other.valueC;
    return *this;
}
