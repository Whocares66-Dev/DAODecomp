#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <NxCooking.h>

struct CookClothInput {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    const void* unk14;
    const void* unk18;
    int unk1C;
    int unk20;
    int unk24;
    const void* unk28;
    const void* unk2C;
    int unk30;
    float unk34;
};

struct ClothStream {
    int unk0;
    NxStream* unk4;
};



namespace Physics {
class PhysicsManager {
public:
    virtual ~PhysicsManager();
    virtual void GetMemoryFootprint(unsigned int* amount, unsigned int* second);
    virtual bool Lock(bool wait);
    virtual void Unlock();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void CreateWorld();
    virtual void vf1C();
    virtual void CookConvexMesh();
    virtual void CookTriangleMesh();
    virtual bool CookClothMesh(CookClothInput* input, ClothStream* stream);
private:
    int unk4[9];
};
}

// FUNCTION: 0x008196F0
bool Physics::PhysicsManager::CookClothMesh(CookClothInput* input, ClothStream* stream) {
    NxClothMeshDesc d;
    d.numVertices = input->unk4;
    d.numTriangles = input->unk8;
    d.pointStrideBytes = input->unkC;
    d.triangleStrideBytes = input->unk10 * 3;
    d.points = input->unk14;
    d.triangles = input->unk18;
    d.flags = input->unk1C;
    d.vertexMassStrideBytes = input->unk20;
    d.vertexFlagStrideBytes = input->unk24;
    d.vertexMasses = input->unk28;
    d.vertexFlags = input->unk2C;
    d.weldingDistance = input->unk34;
    NxStream* s = stream->unk4;
    if (NxCookClothMesh(d, *s)) return true;
    return false;
}
