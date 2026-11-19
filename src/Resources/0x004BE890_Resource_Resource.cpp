namespace std {
class wstring {
public:
    wstring();
    int pad[7];
};
}

class Resource {
public:
    Resource();
    std::wstring name;      // +0x0
    void* source;           // +0x1C
    void* bytes;            // +0x20
    int unk24;              // +0x24
    unsigned int offset;    // +0x28
    unsigned int fileSize;  // +0x2C
    unsigned int length;    // +0x30
    int state;              // +0x34
    unsigned short unk38;   // +0x38
    unsigned char unk3A;    // +0x3A
    bool unk3B;             // +0x3B
    bool borrowed;          // +0x3C
    bool read;              // +0x3D
};

// FUNCTION: 0x004BE890
Resource::Resource()
    : source(0), bytes(0), unk24(0), offset(0xffffffff), fileSize(0xffffffff), length(0xffffffff), state(0) {
    unk38 = 0;
    unk3A = 0;
    unk3B = false;
    borrowed = false;
    read = false;
}
