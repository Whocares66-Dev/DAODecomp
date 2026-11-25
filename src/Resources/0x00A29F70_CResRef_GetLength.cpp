class CResRef {
public:
    int pad0[8];
    char unk20;
    char unk21[0x20];
    unsigned char GetLength() const;
};

// FUNCTION: 0x00A29F70
unsigned char CResRef::GetLength() const {
    unsigned char i = 0;
    do {
        if (unk21[i] == 0) {
            break;
        }
        ++i;
    } while (i < 0x20);
    return i;
}
