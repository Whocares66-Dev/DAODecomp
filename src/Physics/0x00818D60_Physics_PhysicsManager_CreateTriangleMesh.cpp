// Candidate for 0x00818D60 Physics::PhysicsManager::CreateTriangleMesh.

#include "Physics/MemoryStream.h"  // verified class header (tools/adopt.py)
inline NxStream::~NxStream() {}

namespace Physics {

class IStreamConsumer {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void* unk20(const MemoryReadStream& readStream);
};

class PhysicsManager {
public:
    void* CreateTriangleMesh(void* stream);
private:
    int pad0[10];
    IStreamConsumer* unk28;
};

}

// FUNCTION: 0x00818D60
void* Physics::PhysicsManager::CreateTriangleMesh(void* stream) {
    return unk28->unk20(((MemoryStream*)stream)->MakeReadStream());
}
