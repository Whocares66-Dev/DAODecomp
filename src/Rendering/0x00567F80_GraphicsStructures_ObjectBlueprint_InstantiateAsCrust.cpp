#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include "ResourceHandle.h"
// The verified headers carry private, minimal dependency declarations.
// Keep those distinct from the fuller declarations used by this translation unit.
#include "GraphicsStructures/RemoteMaterial.h"
#define Object NodeOwner
#define ObjectNodeBlueprint NodeBlueprint
#include "GraphicsStructures/ObjectNode.h"
#undef ObjectNodeBlueprint
#undef Object


#include "Multithreading/SynchSafePointer.h"

namespace CrustStd { template<class T> class vector { public: int pad[4]; void resize(unsigned); }; }
namespace GraphicsStructures {
class Object;
class ObjectNode;
class ObjectBlueprint;
class SortVectorHost {
public:
    int pad[1];
    void SortVector(unsigned char* pred);
};
class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void vf1();
    virtual ObjectNode* Instantiate(void* p44, void* p48, Object* owner, void* crustTarget, ObjectBlueprint* bp, unsigned readerWord);
    virtual void vf3();
    virtual unsigned GetTreeSize(void* crustTarget);
};
class Object {
public:
    Object(const ECBase::ECString& name, unsigned a, unsigned b, unsigned c, bool flag);
    char pad0[0x40];
    ResourceHandle blueprintRef;   // +0x40
    int pad48[4];
    ObjectNode* rootNode;          // +0x58
    char pad1[0x140 - 0x5c];
    Math::Vector4f boundsMin;      // +0x140
    Math::Vector4f boundsMax;      // +0x150
    char pad2[0x1d4 - 0x160];
    CrustStd::vector<int> exportValues;      // +0x1d4
    SortVectorHost exportCopies;   // +0x1e4
    char pad3[0x278 - 0x1e8];
    bool isCrustEffect;            // +0x278
    char pad4[0x2f4 - 0x279];
    RemoteMaterial* remoteMaterial;          // +0x2f4
    char pad5[0x18];
};

class ObjectBlueprint : public Graphics::IMemoryFootprint {
public:
    int pad0;                      // +0x4
    ECBase::ECString baseName;         // +0x8
    char pad1[0x44 - 0x24];
    ObjectNodeBlueprint* rootNodeBlueprint; // +0x44
    unsigned readerWord;           // +0x48
    char pad2[0x70 - 0x4c];
    long instanceCount;            // +0x70 (long: `copy + instanceCount` calls ECString::operator+(long) 0x004C3510)
    char pad3[0x7c - 0x74];
    unsigned exportValueCount;     // +0x7c
    char pad4[0x90 - 0x80];
    bool hasRemoteMaterial;        // +0x90
    bool remoteMaterialInvertFresnel; // +0x91
    char pad5[2];
    float remoteMaterialFresnelFalloff; // +0x94
    char pad6[0xa0 - 0x98];
    Math::Vector4f remoteMaterialTint; // +0xa0
    ECBase::ECString remoteMaterialDecal;  // +0xb0
    float remoteMaterialAlpha;     // +0xcc
    char pad8[0xe0 - 0xd0];
    Math::Vector4f boxMin;         // +0xe0
    Math::Vector4f boxMax;         // +0xf0

    void BuildExportValues(Object* o);
    GraphicsStructures::Object* InstantiateAsCrust(const ECBase::ECString& name, void* crustTarget, unsigned a, unsigned b, unsigned c);
};
}

// the point a homogeneous vector stands for (NormalizeW on a copy)
static __forceinline Math::Vector4f NormalizedW(const Math::Vector4f& v) { Math::Vector4f t(v); t.NormalizeW(); return t; }

// FUNCTION: 0x00567F80
GraphicsStructures::Object* GraphicsStructures::ObjectBlueprint::InstantiateAsCrust(const ECBase::ECString& name, void* crustTarget, unsigned a, unsigned b, unsigned c)
{
    ECBase::ECString copy(name);
    if (copy.size() == 0) {
        ++instanceCount;
        copy = baseName;
        unsigned idx = (unsigned)copy.find_first_of(L".", 0);
        if (idx != 0xffffffff) {
            copy = copy.CheckedSubstring(0, idx);
        }
        if (instanceCount > 1) {
            copy = copy + instanceCount;
        }
    }
    Object* ownerObject = new Object(copy, a, b, c, false);
    ownerObject->blueprintRef = (const ResourceHandle&)Multithreading::SynchSafePointer<ObjectBlueprint>(this);
    ownerObject->isCrustEffect = true;
    if (hasRemoteMaterial) {
        ownerObject->remoteMaterial = new RemoteMaterial(ownerObject, remoteMaterialDecal, remoteMaterialTint, remoteMaterialFresnelFalloff, remoteMaterialInvertFresnel, remoteMaterialAlpha);
    }
    unsigned treeSize = rootNodeBlueprint->GetTreeSize(crustTarget);
    void* buf = ::operator new(treeSize);
    ownerObject->exportValues.resize(exportValueCount);
    unsigned count = 0;
    ownerObject->rootNode = rootNodeBlueprint->Instantiate(&buf, &count, ownerObject, crustTarget, this, readerWord);
    ownerObject->boundsMin.v = NormalizedW(boxMin).v;
    ownerObject->boundsMax.v = NormalizedW(boxMax).v;
    unsigned char sortBuf;
    ownerObject->exportCopies.SortVector(&sortBuf);
    ownerObject->rootNode->AttachToObject();
    BuildExportValues(ownerObject);
    return ownerObject;
}
