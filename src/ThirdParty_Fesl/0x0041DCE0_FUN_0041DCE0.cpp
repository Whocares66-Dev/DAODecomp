struct Packet {
    char pad0[4];
    unsigned char field4;
    unsigned char field5;
    unsigned short field6;
    unsigned char field8;
    unsigned char field9;
    unsigned char fieldA;
    unsigned char Equals(const Packet& other) const;
};

// FUNCTION: 0x0041DCE0
unsigned char Packet::Equals(const Packet& other) const {
    return field6 == other.field6 && field4 == other.field4 &&
        field5 == other.field5 && field8 == other.field8 &&
        field9 == other.field9 && fieldA == other.fieldA;
}


