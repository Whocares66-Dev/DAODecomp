namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Physics {
class Inner : public Graphics::IMemoryFootprint {
public:
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) {}
};
class MemoryBuffer {
public:
    int unk0;
    Inner imf;
};

struct Holder {
    MemoryBuffer* p;
    bool Valid() const { return p != 0; }
    Inner* Get() const { return &p->imf; }
};

class MemoryStream : public Graphics::IMemoryFootprint {
public:
    int handle;
    virtual void storeByte();
    virtual void storeWord();
    virtual void storeDword();
    virtual void storeFloat();
    virtual void storeDouble();
    virtual void storeBuffer();
    virtual void Clone();
    virtual ~MemoryStream();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};
}

// FUNCTION: 0x00830030
void Physics::MemoryStream::GetMemoryFootprint(unsigned int* bytesA, unsigned int* bytesB) {
    unsigned int* a = bytesA;
    unsigned int* b = bytesB;
    *a = 0;
    *b = 0;
    *a = *a + 8;
    if (handle != 0) {
        (*(MemoryBuffer* volatile*)&handle)->imf.GetMemoryFootprint(reinterpret_cast<unsigned int*>(&bytesB),
                              reinterpret_cast<unsigned int*>(&bytesA));
    }
}
