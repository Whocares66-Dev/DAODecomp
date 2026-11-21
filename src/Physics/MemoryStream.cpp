#include "../../include/Physics/MemoryStream.h"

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
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
    int unk8;
    int unkC;
    int unk10;
    int unk14;
};
}

// From src/Physics/0x0082FF70_Physics_MemoryStream_storeByte.cpp
// FUNCTION: 0x0082FF70
Physics::MemoryStream* Physics::MemoryStream::storeByte(unsigned char value) {
    buffer->storeByte(value);
    return this;
}

// From src/Physics/0x0082FF90_Physics_MemoryStream_storeWord.cpp
// FUNCTION: 0x0082FF90
Physics::MemoryStream* Physics::MemoryStream::storeWord(int value) {
    this->buffer.p->slot8(value);
    return this;
}

// From src/Physics/0x0082FFB0_Physics_MemoryStream_storeDword.cpp
// FUNCTION: 0x0082FFB0
void* Physics::MemoryStream::storeDword(int value)
{
    buffer.p->storeDword(value);
    return this;
}

// From src/Physics/0x0082FFD0_Physics_MemoryStream_storeFloat.cpp
// FUNCTION: 0x0082FFD0
Physics::MemoryStream* Physics::MemoryStream::storeFloat(float v) {
    buffer.p->storeFloatValue(v);
    return this;
}

// From src/Physics/0x0082FFF0_Physics_MemoryStream_storeDouble.cpp
// FUNCTION: 0x0082FFF0
Physics::MemoryStream* Physics::MemoryStream::storeDouble(double value)
{
    buffer.p->slot11(value);
    return this;
}

// From src/Physics/0x00830010_Physics_MemoryStream_storeBuffer.cpp
// FUNCTION: 0x00830010
Physics::MemoryStream* Physics::MemoryStream::storeBuffer(int a, int b)
{
    this->buffer.p->storeBuffer(a, b);
    return this;
}

// From src/Physics/0x00830030_Physics_MemoryStream_GetMemoryFootprint.cpp
// FUNCTION: 0x00830030
void Physics::MemoryStream::GetMemoryFootprint(unsigned int* bytesA, unsigned int* bytesB) {
    unsigned int* a = bytesA;
    unsigned int* b = bytesB;
    *a = 0;
    *b = 0;
    *a = *a + 8;
    if (buffer.p != 0) {
        (*(MemoryBuffer* volatile*)&buffer.p)->imf.GetMemoryFootprint(reinterpret_cast<unsigned int*>(&bytesB),
                              reinterpret_cast<unsigned int*>(&bytesA));
    }
}

// From src/Physics/0x00830090_Physics_MemoryStream_MemoryStream.cpp
// FUNCTION: 0x00830090
Physics::MemoryStream::MemoryStream() : buffer(reinterpret_cast<MemoryBuffer*>(new Physics::MemoryWriteStream())) {}

// From src/Physics/0x00830100_Physics_MemoryStream_MemoryStream.cpp
// FUNCTION: 0x00830100
Physics::MemoryStream::~MemoryStream() {
}



// From src/Physics/0x00830160_Physics_MemoryStream_MakeReadStream.cpp
// FUNCTION: 0x00830160
Physics::MemoryReadStream Physics::MemoryStream::MakeReadStream() {
    Physics::MemoryStreamData* d = reinterpret_cast<MemoryStreamData*>(this->buffer.p);
    return Physics::MemoryReadStream(d->unk8, d->unk10);
}

// From src/Physics/0x00830190_Physics_MemoryStream_Clone.cpp
// FUNCTION: 0x00830190
Physics::MemoryStream* Physics::MemoryStream::Clone() {
    MemoryStream* result = new MemoryStream();
    if (result->buffer.p) {
        delete result->buffer.p;
        result->buffer.p = 0;
    }
    MemoryBuffer* src = buffer.p;
    result->buffer.p = src->Clone();
    return result;
}



