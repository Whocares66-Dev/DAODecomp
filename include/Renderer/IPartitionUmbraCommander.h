#pragma once

#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
#include <xmmintrin.h>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)


namespace Stub {
struct Stub0 {
    void* ClearDword_0x0() throw();
};
}

#include "Umbra/Commander.h"

namespace std {
// VC8 <vector>: sizeof(Partition) changes from 1717 to 1732. Keep the matched layout.
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace Renderer {
namespace ShadowMaps {
struct Partition {
    char pad0[0x6b4];
    std::vector<unsigned> unk6B4;
    void AddSphere(float* center, float radius);
};
}
}

namespace Math { class Sphere; }
namespace Graphics {
struct IRenderableNode_data {
    unsigned unk4, unk8;
    int stamp;
};
}

namespace Graphics {
struct IRenderableNode {
    virtual int GetPrimitiveCount();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual bool vf20();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12();
    virtual void vfunction13();
    virtual void vfunction14();
    virtual void vfunction15();
    virtual void vfunction16();
    virtual void vfunction17();
    virtual void vfunction18();
    virtual void vfunction19();
    virtual void vfunction20();
    virtual void vfunction21();
    virtual void vfunction22();
    virtual void vfunction23();
    virtual void vfunction24();
    virtual void vfunction25();
    virtual void vfunction26();
    virtual void vfunction27();
    virtual void vfunction28();
    virtual void vfunction29();
    virtual void vfunction30();
    virtual unsigned char GetWorldBoundingSphere(Math::Sphere* sphere);
    virtual void vfunction32();
    virtual char* GetOwnerRenderable();
    virtual ~IRenderableNode();
    IRenderableNode_data data;
    int pad10[5];
    unsigned flags;
    void SyncUmbraProperties(unsigned oldFlags);
};
}

struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    Vector3();
};

struct __declspec(align(16)) Vector4 {
    float x, y, z, w;
};

struct UserPointer {
    Graphics::IRenderableNode* node;
    Graphics::IBaseObject* object;
};

namespace Renderer {
class IPartitionUmbraCommander : public Umbra::Commander {
public:
    virtual ~IPartitionUmbraCommander();  // slot 0, 0x00451CD0
    virtual void command(unsigned int command);  // new slot 1, matched, 0x004552A0
    __forceinline IPartitionUmbraCommander() : Umbra::Commander() {
        partition8 = 0;
        ((Stub::Stub0*)&unkC)->ClearDword_0x0();
    }
    static void EnsureInstance();
    void MarkObjectInPartition(Graphics::IBaseObject* object);
    void MarkNodeInPartition(Graphics::IRenderableNode* node, Graphics::IBaseObject* bounds);
    ShadowMaps::Partition* partition8;  // +0x8 own, 2 files; also: int unk8 (own, 1 files)
    unsigned unkC;  // +0xC own, 1 files [width from tsv]; also: unsigned int unkC (own, 1 files), int unkC (own, 1 files)
    unsigned unk10;  // +0x10 own, 1 files [width from tsv]; also: unsigned int unk10 (own, 1 files), int unk10 (own, 1 files)
};
}
