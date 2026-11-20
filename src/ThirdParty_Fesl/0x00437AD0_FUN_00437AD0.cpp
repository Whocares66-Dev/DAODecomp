struct FeslDateTime { int data[3]; FeslDateTime& operator=(const FeslDateTime&); };
struct FeslRecord {
    int a, b, c, d;
    FeslDateTime date;
    int e;
    unsigned char bytes20[0x20];
    unsigned char bytes40[0x20];
    FeslRecord& operator=(const FeslRecord& rhs);
};
// FUNCTION: 0x00437AD0
FeslRecord& FeslRecord::operator=(const FeslRecord& rhs) {
    a = rhs.a; b = rhs.b; volatile int* dstc = &c; *dstc = rhs.c;
    int dcopy = rhs.d;
    d = dcopy;
    date = rhs.date;
    e = rhs.e;
    for (int i = 0; i < 0x20; ++i) bytes20[i] = rhs.bytes20[i];
    for (int j = 0; j < 0x20; ++j) bytes40[j] = rhs.bytes40[j];
    return *this;
}
