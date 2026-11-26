#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

struct NxVec3 { float x, y, z; };

namespace Physics {

class PhysicsNxActorTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual bool vf74();
};

template<class T>
class PhysicsNxActorVariableSet {
public:
    void UnmuteErrors();
    virtual ~PhysicsNxActorVariableSet() {}
    PhysicsNxActorTarget* unk4;
    char pad8[0xc];
    bool unk14;
    bool unk15;
};

}

extern bool g_physicsReportErrors;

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
    virtual void storeWord(unsigned short value) = 0;
    virtual void* storeDword(unsigned int value) = 0;
    virtual void* storeDword(int value) = 0;
    virtual void storeDouble() = 0;
    virtual void storeBuffer(void* buf, unsigned int size) = 0;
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
    virtual void storeWord(unsigned short value);
    virtual void* storeDword(unsigned int value);
    virtual void* storeDword(int value);
    virtual void storeDouble();
    virtual void storeBuffer(void* buf, unsigned int size);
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
    unsigned short* cursor;   // +0x8
    unsigned short readWord();
};

}

// From src/Physics/0x008389C0_Physics_PhysicsNxActorVariableSet_UnmuteErrors.cpp
// FUNCTION: 0x008389C0
void Physics::PhysicsNxActorVariableSet<NxVec3>::UnmuteErrors()
{
    if (!unk4->vf74() && unk15) {
        g_physicsReportErrors = true;
    }
}

// From src/Physics/0x0083A2E0_Physics_MemoryWriteStream_storeWord.cpp
// FUNCTION: 0x0083A2E0
void Physics::MemoryWriteStream::storeWord(unsigned short value)
{
    this->storeBuffer(&value, 2);
}

// From src/Physics/0x0083A590_Physics_MemoryReadStream_readWord.cpp
// FUNCTION: 0x0083A590
unsigned short Physics::MemoryReadStream::readWord()
{
    unsigned short* p = this->cursor;
    unsigned short v = *p;
    this->cursor = p + 1;
    return v;
}
