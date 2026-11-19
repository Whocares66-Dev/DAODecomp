namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Physics {
struct MemoryStreamData {
    int pad0[2];
    int unk8;
    int pad1;
    int unk10;
};

class MemoryReadStream {
public:
    MemoryReadStream(int a, int b) : unk4(a), unk8(a), unkC(b) {}
    virtual ~MemoryReadStream() {}
    int unk4;
    int unk8;
    int unkC;
};

class MemoryStream : public Graphics::IMemoryFootprint {
public:
    MemoryStreamData* footprintData;
    virtual void storeByte();
    virtual void storeWord();
    virtual void storeDword();
    virtual void storeFloat();
    virtual void storeDouble();
    virtual void storeBuffer();
    virtual void Clone();
    virtual ~MemoryStream();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
    MemoryReadStream MakeReadStream();
};
}

// FUNCTION: 0x00830160
Physics::MemoryReadStream Physics::MemoryStream::MakeReadStream() {
    Physics::MemoryStreamData* d = this->footprintData;
    return Physics::MemoryReadStream(d->unk8, d->unk10);
}
