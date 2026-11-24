#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
// Dependency.h supplies independent partial declarations for these names.
#define Object DependencyObjectHeaderView
#define wstring DependencyWideString
#include "GraphicsStructures/Dependency.h"
#undef wstring
#undef Object
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88();
    virtual void RegisterPhysics(void* scene);
};

}
namespace Graphics {
class IBaseObject {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C();
    virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC();
    virtual void vB0(); virtual void vB4(); virtual void vB8(); virtual void vBC();
    virtual void vC0(); virtual void vC4(); virtual void vC8(); virtual void vCC();
    virtual void vD0();
    virtual void BindEmittersToPhysics(void* arg);
};
}

// This pointer-vector specialization retains the object's three-pointer storage.
namespace std {
template<> class vector<GraphicsStructures::ObjectNodeEmitter*> {
public:
    typedef GraphicsStructures::ObjectNodeEmitter* T;
    static T s_default;
    T* first; T* last; T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int i) { if(i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } return s_default; }
};
}
// Preserve this partial object's offsets while using the header's default element.
namespace ObjectStorage {
template<class T> struct PointerArray {
    T* first; T* last; T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int i) { if(i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; } return ECBase::ECDynArray<T>::s_default; }
};
}

namespace GraphicsStructures {
class Object {
public:
    bool AttachToPhysicsScene(void* physicsScene);
    void CreateNodePhysicsActors();
private:
    char pad0[0x2C];
    unsigned int groupsMask;
    bool groupsMaskPending;
    char pad1[0x98 - 0x31];
    std::vector<ObjectNodeEmitter*> emitters;
    char pad2[0xF4 - 0xA4];
    Math::Vector4f place;
    char pad3[0x1B0 - 0x104];
    Physics::PhysicsObject* physicsObject;
    char pad4[0x25C - 0x1B4];
    ObjectStorage::PointerArray<Dependency*> dependents;
};
}

__declspec(align(16)) struct Vec4fAligned {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x0054E880
bool GraphicsStructures::Object::AttachToPhysicsScene(void* physicsScene)
{
    void* node = ((char*)this - 0xC) != 0 ? (void*)this : 0;
    float inv;
    if (place.w != 0.0f) {
        inv = 1.0f / place.w;
    } else {
        inv = 1.0f;
    }
    Vec4fAligned pos;
    pos.x = inv * place.x;
    pos.y = place.y * inv;
    pos.z = inv * place.z;

    // The header's vf04 has no recovered signature. This call-site view
    // supplies its two arguments and pointer result while retaining virtual dispatch.
    struct SceneCreationCall {
        virtual void slot0() = 0;
        virtual Physics::PhysicsObject* Invoke(void*, void*) = 0;
    };
    Physics::PhysicsScene* scene = (Physics::PhysicsScene*)physicsScene;
    Physics::PhysicsObject* newObj = reinterpret_cast<SceneCreationCall*>(scene)->Invoke(&pos, node);
    Physics::PhysicsObject* old = physicsObject;
    if (old != 0) {
        delete old;
    }
    physicsObject = newObj;
    typedef void (__thiscall *SetObjectState)(Physics::PhysicsObject*, int);
    ((SetObjectState)(*(void***)newObj)[14])(newObj, 1);
    ((Object*)((char*)this - 0xC))->CreateNodePhysicsActors();
    physicsObject->CreateJoints();
    physicsObject->CreateLinkedObjects();
    physicsObject->AttachCloths();
    if (groupsMaskPending) {
        physicsObject->SetGroupsMask(groupsMask);
        groupsMaskPending = false;
    } else {
        groupsMask = physicsObject->GetGroupsMask();
    }
    ((SetObjectState)(*(void***)physicsObject)[14])(physicsObject, 2);

    for (unsigned int i = 0; i < emitters.size(); ++i) {
        ObjectNodeEmitter** pe;
        pe = &emitters[i];
        (*pe)->RegisterPhysics(physicsScene);
    }

    for (unsigned int i = 0; i < dependents.size(); ++i) {
        Dependency** pd;
        pd = &dependents[i];
        Dependency* d = *pd;
        typedef bool (__thiscall *DependencyPredicate)(Dependency*);
        if (((DependencyPredicate)(*(void***)d)[5])(d)) {
            if (((DependencyPredicate)(*(void***)d)[6])(d)) {
                DependencyObjectHeaderView* follower = static_cast<GraphicsStructures::ObjectAttachDependency*>(d)->follower;
                void* p = follower != 0 ? (void*)((char*)follower + 8) : 0;
                ((Graphics::IBaseObject*)((char*)this - 4))->BindEmittersToPhysics(p);
            }
        }
    }
    return true;
}

