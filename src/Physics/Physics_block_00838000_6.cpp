#include "NxMat34.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include <string.h>

extern unsigned char g_physicsReportErrors;



namespace Physics {

class PhysicsNxActorTarget;

template<class T>
class PhysicsNxActorVariableSet {
public:
    void UnmuteErrors();
    virtual ~PhysicsNxActorVariableSet() {}
    PhysicsNxActorTarget* unk4;
    char pad8[0x31];
    char unk39;
};

}

typedef char (__thiscall *Physics_VirtFn)(void* self);

// best attempt, score 8 (0 = match), Claude Sonnet 5.5: NAME: 0x0083A560 Physics::MemoryWriteStream::~MemoryWriteStream cannot be right as the +4 vftable slot 0: it is the adjustor thunk (this-4) into the scalar deleting destructor, which the compiler names 'scalar deleting destructor'. Bytes 0 differ, score 8. Slot 9/10 storeDword fixed by declaring overloads storeDword(unsigned) and storeDword(int) in NxStream and MemoryWriteStream (the library names both slots storeDword).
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
    virtual void storeBuffer() = 0;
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
    virtual void storeBuffer();
    virtual void GetMemoryFootprint(int* a, int* b);
    int unk8;
    int unkC;
    int unk10;
    int unk14;
};
}

namespace Physics {

class MemoryReadStream {
public:
    int pad0[2];
    unsigned char* cursor;   // +0x8
    void readBuffer(void* dst, unsigned int size);
};

}

// From src/Physics/0x00838A40_Physics_PhysicsNxActorVariableSet_UnmuteErrors.cpp
// FUNCTION: 0x00838A40
template<class T>
void Physics::PhysicsNxActorVariableSet<T>::UnmuteErrors()
{
    if (!((Physics_VirtFn*)*(void**)this->unk4)[29](this->unk4) && this->unk39 != 0) {
        g_physicsReportErrors = 1;
    }
}

template void Physics::PhysicsNxActorVariableSet<NxMat34>::UnmuteErrors();

// From src/Physics/0x0083A3F0_Physics_MemoryWriteStream_MemoryWriteStream.cpp
// FUNCTION: 0x0083A3F0
Physics::MemoryWriteStream::MemoryWriteStream()
{
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
}

// From src/Physics/0x0083A5F0_Physics_MemoryReadStream_readBuffer.cpp
// FUNCTION: 0x0083A5F0
void Physics::MemoryReadStream::readBuffer(void* dst, unsigned int size)
{
    memcpy(dst, this->cursor, size);
    this->cursor += size;
}
