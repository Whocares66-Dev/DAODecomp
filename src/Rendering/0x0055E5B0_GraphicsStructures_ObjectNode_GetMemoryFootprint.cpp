// Candidate for 0x0055E5B0 GraphicsStructures::ObjectNode::GetMemoryFootprint.

#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
#include "FacialAnimation/IFaceAnimatableNode.h"
namespace Graphics {
class MaterialObjectInstance : public IMemoryFootprint {
public: virtual void GetMemoryFootprint(int*, int*);
};
}
namespace General { class Token { public: virtual ~Token(); }; }
namespace Graphics {
class Batch : public General::Token, public IMemoryFootprint {
public: virtual ~Batch(); virtual void GetMemoryFootprint(int*, int*);
};
}
namespace Physics {
class PhysicsObject {
public: virtual ~PhysicsObject(); virtual void GetMemoryFootprint(int*, int*);
};
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace ECBase {
template<class T> class ECDynArray {
public:
    int proxy;
    T* first;
    T* last;
    int end;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& at(unsigned pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    __forceinline T& operator[](unsigned pos) {
        if (first == 0 || pos >= size())
            return s_default;
        return at(pos);
    }
    static T s_default;
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    virtual void GetMemoryFootprint(int* a, int* b);

    ECBase::ECDynArray<ObjectNode*> children;   // +0x10
    char pad1[0x150 - 0x20];
    Graphics::MaterialObjectInstance* materialInstance;  // +0x150
    char pad2[0x15C - 0x154];
    Physics::PhysicsObject* physicsActor;    // +0x15C
    char pad3[0x16C - 0x160];
    Graphics::Batch* drawBatch;               // +0x16C
};
}

// FUNCTION: 0x0055E5B0
void GraphicsStructures::ObjectNode::GetMemoryFootprint(int* a, int* b)
{
    int ca, cb;
    *a = 0;
    *b = 0;
    {
        int count = (int)children.size();
        for (int i = 0; i < count; ++i) {
            children[i]->GetMemoryFootprint(&ca, &cb);
            *a += ca;
            *b += cb;
        }
    }
    if (materialInstance != 0) {
        materialInstance->GetMemoryFootprint(&ca, &cb);
        *a += ca;
        *b += cb;
    }
    if (physicsActor != 0) {
        physicsActor->GetMemoryFootprint(&ca, &cb);
        *a += ca;
        *b += cb;
    }
    if (drawBatch != 0) {
        drawBatch->GetMemoryFootprint(&ca, &cb);
        *a += ca;
        *b += cb;
    }
}
