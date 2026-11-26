#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

struct NxQuat { float x, y, z, w; };

extern bool g_physicsReportErrors;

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
    virtual void storeDouble(double value) = 0;
    virtual void storeBuffer(void* buffer, unsigned int size) = 0;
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
    virtual void storeDouble(double value);
    virtual void storeBuffer(void* buffer, unsigned int size);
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
    unsigned int* cursor;   // +0x8
    __forceinline unsigned int readU32() {
        unsigned int v = *cursor;
        cursor = cursor + 1;
        return v;
    }
    float readFloat();
};

}

// From src/Physics/0x00838A00_Physics_PhysicsNxActorVariableSet_UnmuteErrors.cpp
// FUNCTION: 0x00838A00
void Physics::PhysicsNxActorVariableSet<NxQuat>::UnmuteErrors()
{
    if (!unk4->vf74() && unk19 != 0) {
        g_physicsReportErrors = true;
    }
}

// From src/Physics/0x0083A320_Physics_MemoryWriteStream_storeDouble.cpp
// FUNCTION: 0x0083A320
void Physics::MemoryWriteStream::storeDouble(double value)
{
    storeBuffer(&value, 8);
}

// From src/Physics/0x0083A5B0_Physics_MemoryReadStream_readFloat.cpp
// FUNCTION: 0x0083A5B0
float Physics::MemoryReadStream::readFloat()
{
    unsigned int b = readU32();
    return *(float*)&b;
}
