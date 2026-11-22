#include <windows.h>
#include <xmmintrin.h>
#include "ResourceHandle.h"
#include "Graphics/IMemoryFootprint.h"

namespace std {
class wstring {
public:
    int unk0; wchar_t buf[8]; unsigned size; unsigned capacity;
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
    wstring& operator=(const wstring& o);
    wstring substr(unsigned pos, unsigned count) const;
    unsigned FUN_004C1090(const wchar_t* s, unsigned pos) const;
    wstring FUN_004C3510(int n) const;
};
}

void* operator_new(unsigned int size);

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    Vector4f() {}
    Vector4f(const Vector4f& o) : x(o.x),y(o.y),z(o.z),w(o.w) {}
    Vector4f* NormalizeW();
    __forceinline Vector4f GetNormalizedW() const { Vector4f t(*this); t.NormalizeW(); return t; }
    __forceinline Vector4f& operator=(const Vector4f& o) { *(__m128*)this = *(const __m128*)&o; return *this; }
};
}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* target;
    bool weak;
    SynchSafePointer(void* object);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace std { template<class T> class vector { public: int pad[4]; void resize(unsigned); }; }
namespace GraphicsStructures {
class Object;
class ObjectNode;
class ObjectBlueprint;
class RemoteMaterial {
public:
    char pad[0x40];
    RemoteMaterial(Object* ownerObject, const void* decalName, const void* tint, float fresnelFalloff, bool invertFresnel, float alpha);
};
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
class ObjectNode {
public:
    virtual ~ObjectNode();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void AttachToObject();
};
class Object {
public:
    Object(const std::wstring& name, unsigned a, unsigned b, unsigned c, bool flag);
    char pad0[0x40];
    ResourceHandle blueprintRef;   // +0x40
    int pad48[4];
    ObjectNode* rootNode;          // +0x58
    char pad1[0x140 - 0x5c];
    Math::Vector4f boundsMin;      // +0x140
    Math::Vector4f boundsMax;      // +0x150
    char pad2[0x1d4 - 0x160];
    std::vector<int> exportValues;      // +0x1d4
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
    std::wstring baseName;         // +0x8
    char pad1[0x44 - 0x24];
    ObjectNodeBlueprint* rootNodeBlueprint; // +0x44
    unsigned readerWord;           // +0x48
    char pad2[0x70 - 0x4c];
    int instanceCount;             // +0x70
    char pad3[0x7c - 0x74];
    unsigned exportValueCount;     // +0x7c
    char pad4[0x90 - 0x80];
    bool hasRemoteMaterial;        // +0x90
    bool remoteMaterialInvertFresnel; // +0x91
    char pad5[2];
    float remoteMaterialFresnelFalloff; // +0x94
    char pad6[0xa0 - 0x98];
    Math::Vector4f remoteMaterialTint; // +0xa0
    std::wstring remoteMaterialDecal;  // +0xb0
    float remoteMaterialAlpha;     // +0xcc
    char pad8[0xe0 - 0xd0];
    Math::Vector4f boxMin;         // +0xe0
    Math::Vector4f boxMax;         // +0xf0

    void BuildExportValues(Object* o);
    GraphicsStructures::Object* InstantiateAsCrust(const std::wstring& name, void* crustTarget, unsigned a, unsigned b, unsigned c);
};
}

// FUNCTION: 0x00567F80
GraphicsStructures::Object* GraphicsStructures::ObjectBlueprint::InstantiateAsCrust(const std::wstring& name, void* crustTarget, unsigned a, unsigned b, unsigned c)
{
    std::wstring copy(name);
    if (copy.size == 0) {
        ++instanceCount;
        copy = baseName;
        unsigned idx = copy.FUN_004C1090(L".", 0);
        if (idx != 0xffffffff) {
            copy = copy.substr(0, idx);
        }
        if (instanceCount > 1) {
            copy = copy.FUN_004C3510(instanceCount);
        }
    }
    Object* ownerObject = new Object(copy, a, b, c, false);
    ownerObject->blueprintRef = (const ResourceHandle&)Multithreading::SynchSafePointer<ObjectBlueprint>(this);
    ownerObject->isCrustEffect = true;
    if (hasRemoteMaterial) {
        ownerObject->remoteMaterial = new RemoteMaterial(ownerObject, &remoteMaterialDecal, &remoteMaterialTint, remoteMaterialFresnelFalloff, remoteMaterialInvertFresnel, remoteMaterialAlpha);
    }
    unsigned treeSize = rootNodeBlueprint->GetTreeSize(crustTarget);
    void* buf = operator_new(treeSize);
    ownerObject->exportValues.resize(exportValueCount);
    unsigned count = 0;
    ownerObject->rootNode = rootNodeBlueprint->Instantiate(&buf, &count, ownerObject, crustTarget, this, readerWord);
    ownerObject->boundsMin = boxMin.GetNormalizedW();
    ownerObject->boundsMax = boxMax.GetNormalizedW();
    unsigned char sortBuf;
    ownerObject->exportCopies.SortVector(&sortBuf);
    ownerObject->rootNode->AttachToObject();
    BuildExportValues(ownerObject);
    return ownerObject;
}
