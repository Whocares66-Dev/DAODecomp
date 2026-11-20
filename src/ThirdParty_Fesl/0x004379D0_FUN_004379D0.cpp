struct FeslDateTime {
    int year, month, day;
    FeslDateTime& operator=(const FeslDateTime& rhs);
};

struct FeslPacketHeader {
    unsigned a, b, c, d;
};

struct FeslPacketCopy {
    FeslPacketHeader hdr;
    FeslDateTime date1;
    FeslDateTime date2;
    unsigned value;
    unsigned char first[32];
    unsigned char second[32];
    FeslPacketCopy* copy(const FeslPacketCopy& source);
};

// FUNCTION: 0x004379D0
FeslPacketCopy* FeslPacketCopy::copy(const FeslPacketCopy& src) {
    FeslPacketCopy* self = this;
    this->hdr = src.hdr;
    this->date1 = src.date1;
    this->date2 = src.date2;
    this->value = src.value;
    for (int i = 0; i != 32; ++i)
        this->first[i] = src.first[i];
    for (int j = 0; j != 32; ++j)
        this->second[j] = src.second[j];
    return self;
}
