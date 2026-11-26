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
    void MuteErrors();
    virtual ~PhysicsNxActorVariableSet() {}
    PhysicsNxActorTarget* unk4;
    char pad8[0xc];
    bool unk14;
    bool unk15;
};

}

extern char g_physicsReportErrors;

class NxUserTriggerReport {
public:
    virtual void onTrigger() = 0;
    virtual ~NxUserTriggerReport();
};

namespace Physics {
class PhysicsTriggerReport : public NxUserTriggerReport {
public:
    PhysicsTriggerReport();
    virtual void onTrigger();
    int unk4;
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
    virtual void storeByte(unsigned char value) = 0;
    virtual void storeWord() = 0;
    virtual void* storeDword(unsigned int value) = 0;
    virtual void* storeDword(int value) = 0;
    virtual void storeDouble() = 0;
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

namespace Physics {

class MemoryReadStream {
public:
    int pad0[2];
    unsigned char* cursor;   // +0x8
    unsigned char readByte();
};

}

// From src/Physics/0x008389A0_Physics_PhysicsNxActorVariableSet_MuteErrors.cpp
// FUNCTION: 0x008389A0
void Physics::PhysicsNxActorVariableSet<NxVec3>::MuteErrors()
{
    if (!unk4->vf74() && unk15) {
        g_physicsReportErrors = false;
    }
}

// From src/Physics/0x00838DC0_Physics_PhysicsTriggerReport_PhysicsTriggerReport.cpp
// FUNCTION: 0x00838DC0
Physics::PhysicsTriggerReport::PhysicsTriggerReport()
{
    unk4 = 0;
}

// From src/Physics/0x0083A2C0_Physics_MemoryWriteStream_storeByte.cpp
// FUNCTION: 0x0083A2C0
void Physics::MemoryWriteStream::storeByte(unsigned char value)
{
    storeBuffer(&value, 1);
}

// From src/Physics/0x0083A580_Physics_MemoryReadStream_readByte.cpp
// FUNCTION: 0x0083A580
unsigned char Physics::MemoryReadStream::readByte()
{
    unsigned char* p = this->cursor;
    unsigned char v = *p;
    this->cursor = p + 1;
    return v;
}
