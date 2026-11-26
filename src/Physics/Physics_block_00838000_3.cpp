#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

struct NxQuat { float x, y, z, w; };

extern char g_physicsReportErrors;

namespace Physics {

template<class T>
class PhysicsNxActorVariableSet {
public:
    PhysicsNxActorVariableSet() : unk4(0), unk18(0), unk19(0) {}
    virtual ~PhysicsNxActorVariableSet() {}
    void MuteErrors();
    int unk4;
    char pad8[0x10];
    char unk18;
    char unk19;
};

}

class NxStream {
public:
    virtual ~NxStream();
    virtual void readByte() = 0;
    virtual void readWord() = 0;
    virtual void readDword() = 0;
    virtual void readFloat() = 0;
    virtual void readDouble() = 0;
    virtual void readBuffer() = 0;
    virtual void storeByte() = 0;
    virtual void storeWord() = 0;
    virtual void* storeDword(unsigned int value) = 0;
    virtual void* storeDword(int value) = 0;
    virtual void storeDouble() = 0;
    virtual void* storeBuffer(const void* data, unsigned int size) = 0;
};

namespace Graphics {

}

namespace Physics {
class MemoryWriteStream : public NxStream, public Graphics::IMemoryFootprint {
public:
    MemoryWriteStream();
    virtual void Clone();
    virtual ~MemoryWriteStream();
    virtual void readByte();
    virtual void readWord();
    virtual void readDword();
    virtual void readFloat();
    virtual void readDouble();
    virtual void readBuffer();
    virtual void storeByte();
    virtual void storeWord();
    virtual void* storeDword(unsigned int value);
    virtual void* storeDword(int value);
    virtual void storeDouble();
    virtual void* storeBuffer(const void* data, unsigned int size);
    virtual void GetMemoryFootprint(int* a, int* b);
    int unk8;
    int unkC;
    int unk10;
    int unk14;
};
}

namespace Physics {
struct MemoryReadStream {
    int pad0[2];
    int* unk08;   // read cursor: returns *cursor, then advances it by one dword

    int readDword();
};
}

// From src/Physics/0x008389E0_Physics_PhysicsNxActorVariableSet_MuteErrors.cpp
// FUNCTION: 0x008389E0
template<class T>
void Physics::PhysicsNxActorVariableSet<T>::MuteErrors()
{
    typedef char (__thiscall *VFn)(void*);
    void* obj = (void*)unk4;
    char r = ((*(VFn**)obj)[29])(obj);
    if (r == 0 && unk19 != 0) {
        g_physicsReportErrors = 0;
    }
}

void Physics_MuteErrorsInstance(Physics::PhysicsNxActorVariableSet<NxQuat>* p) { p->MuteErrors(); }

// From src/Physics/0x0083A300_Physics_MemoryWriteStream_storeDword.cpp
// FUNCTION: 0x0083A300
void* Physics::MemoryWriteStream::storeDword(unsigned int value)
{
    return storeBuffer(&value, 4);
}

// From src/Physics/0x0083A5A0_Physics_MemoryReadStream_readDword.cpp
// FUNCTION: 0x0083A5A0
int Physics::MemoryReadStream::readDword()
{
    int* p = unk08;
    int v = *p;
    unk08 = p + 1;
    return v;
}
