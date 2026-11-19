// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4, 0 bytes differ: every byte matches. Only remaining flag is the name check on the import. NAME: 0x00ADA340 'physxloader.dll!NxGetFoundationSDK' cannot be declared as a C++ identifier; the candidate declares `__declspec(dllimport) NxFoundationSDK* NxGetFoundationSDK();`, which matches the IAT call bytes. Shape that matched: plain `new MemoryWriteStream()` with the ctor declared `throw()` (removes the EH frame), dllimport for the import, class with NxStream/IMemoryFootprint bases and unk8/unkC/unk10/unk14.
#include <string.h>
#include <windows.h>

class NxStream {
public:
    virtual ~NxStream();
    virtual void readByte() = 0;
    virtual void readWord() = 0;
    virtual void readDword() = 0;
    virtual void readFloat() = 0;
    virtual void readDouble() = 0;
    virtual void readBuffer() = 0;
    virtual void storeByte(unsigned char value) = 0;
    virtual void storeWord() = 0;
    virtual void* storeDword(unsigned int value) = 0;
    virtual void* storeDword(int value) = 0;
    virtual void storeDouble() = 0;
    virtual void storeBuffer(void* buffer, unsigned int size) = 0;
};

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

class NxAllocator {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void* alloc(unsigned int size, unsigned int hint) = 0;
};

class NxFoundationSDK {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual NxAllocator* getAllocator() = 0;
};

__declspec(dllimport) NxFoundationSDK* NxGetFoundationSDK();
void* operator_new(unsigned int size);

namespace Physics {
class MemoryWriteStream : public NxStream, public Graphics::IMemoryFootprint {
public:
    MemoryWriteStream() throw();
    virtual void* Clone();
    virtual ~MemoryWriteStream();
    virtual void readByte();
    virtual void readWord();
    virtual void readDword();
    virtual void readFloat();
    virtual void readDouble();
    virtual void readBuffer();
    virtual void storeByte(unsigned char value);
    virtual void storeWord();
    virtual void* storeDword(unsigned int value);
    virtual void* storeDword(int value);
    virtual void storeDouble();
    virtual void storeBuffer(void* buffer, unsigned int size);
    virtual void GetMemoryFootprint(int* a, int* b);
    int unk8;
    int unkC;
    int unk10;
    int unk14;
};
}

// FUNCTION: 0x0083A4C0
void* Physics::MemoryWriteStream::Clone()
{
    MemoryWriteStream* dst = new MemoryWriteStream();
    dst->unkC = unkC;
    dst->unk10 = unk10;
    dst->unk14 = unk14;
    NxAllocator* alloc = NxGetFoundationSDK()->getAllocator();
    dst->unk8 = (int)alloc->alloc(unkC, 0);
    memcpy((void*)dst->unk8, (const void*)unk8, unk10);
    return dst;
}
