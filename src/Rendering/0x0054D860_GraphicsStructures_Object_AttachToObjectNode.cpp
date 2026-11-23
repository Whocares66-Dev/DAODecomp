#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
// Isolate the incidental partial Object declaration, as in InvalidateDependencies.
#define Object DependencyObjectHeaderView
#include "GraphicsStructures/Dependency.h"
#undef Object
void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class IBaseObject {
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
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void BindEmittersToPhysics(IBaseObject* object);
};
}

// Candidate for 0x0054D860 GraphicsStructures::Object::AttachToObjectNode.

#include "Math/VectorUA4f.h"

namespace std {
template<class T> class vector {
public:
    void* unk0;
    T* first;
    T* last;
    void* end;
    static T s_default;
    void push_back(const T&);
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) { if(i < this->size()) return this->at(i); return s_default; }
};
}

namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    void UpdateMotionFrames(bool b);
};

class Object;
class ObjectNode;

class ObjectAttachDependency : public Dependency {
public:
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void RemoveFromFollower(void* a);
    virtual void Update(void* a);
    char pad1[0x50 - sizeof(Dependency)];
    ObjectAttachDependency(Object* owner);
    void SetOffsetTranslation(const void* translation);
    void SetOffsetRotation(Math::VectorUA4f v);
};

class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {
public:
    bool AttachToObjectNode(Object* targetObject, ObjectNode* targetNode, const GraphicsStructures::DependencyNodeName* nodeName, const Math::VectorUA4f* offsetTranslation, const Math::VectorUA4f* offsetRotation);
    void EnsureTransformsUpdated();
private:
    // this points at Object+8 (the IBaseObject subobject)
    char pad0[0x98 - 12];
    ECBase::ECDynArray<ObjectNodeEmitter*> emitters;  // Object+0xA0
    char pad1[0xE5 - 0x98 - 0x10];
    bool transformsPending;                           // Object+0xED
    char pad2[0x1F0 - 0xE6];
    ECBase::ECDynArray<Dependency*> dependencies;     // Object+0x1F8
};
}

class Core {
public:
    template<class T> __declspec(noalias) void VectorRemoveValue(T value);
};

// Slot 0x18 is a boolean predicate at this call site.
static __forceinline bool DependencySupportsOffset(GraphicsStructures::Dependency* dependency)
{
    typedef bool (__thiscall *Predicate)(GraphicsStructures::Dependency*);
    return (*reinterpret_cast<Predicate**>(dependency))[6](dependency);
}

// FUNCTION: 0x0054D860
bool GraphicsStructures::Object::AttachToObjectNode(Object* targetObject, ObjectNode* targetNode, const GraphicsStructures::DependencyNodeName* nodeName, const Math::VectorUA4f* offsetTranslation, const Math::VectorUA4f* offsetRotation)
{
    // The verified header leaves the predicate slots void and gives the hooks
    // an unused argument; this call site uses their original no-argument ABI.
    typedef bool (__thiscall *DependencyPredicate)(Dependency*);
    typedef void (__thiscall *DependencyHook)(Dependency*);
    if (targetObject == 0) return false;
    if (targetNode == 0) return false;
    if (((const int*)nodeName)[5] == 0) return false;
    {
        unsigned i=0;
        bool foundTarget = false;
        ECBase::ECDynArray<Dependency*>* array = &dependencies;
        unsigned int count = array->size();
        ObjectAttachDependency* attach = 0;
        bool reusedAttachment = false;
        do {
            if(i >= count) break;
            Dependency* __restrict d = (*array)[i];
            Dependency* value = d;
            bool ok = (*reinterpret_cast<DependencyPredicate**>(d))[5](d);
            if (ok && (void*)d->target == targetObject) {
                foundTarget = true;
                if (d->targetNode != targetNode) {
                    (*reinterpret_cast<DependencyHook**>(d))[8](d);
                    d->Detach();
                    ((Core*)array)->VectorRemoveValue<void*>(&value);
                    delete d;
                } else {
                    attach = (ObjectAttachDependency*)d;
                    d->appliedThisFrame = false;
                    reusedAttachment = true;
                }
            }
            ++i;
        } while (!foundTarget);
        if (attach == 0) {
            ObjectAttachDependency* created = new ObjectAttachDependency((Object*)((char*)this - 8));
            attach = created;
            created->Initialize(targetObject, targetNode, nodeName);
            ((std::vector<unsigned int>*)array)->push_back(*(unsigned int*)&attach);
            (*reinterpret_cast<DependencyHook**>(created))[7](created);
        }
        if (offsetTranslation != 0) {
            if (DependencySupportsOffset((ObjectAttachDependency* volatile&)attach)) {
                ((ObjectAttachDependency* volatile&)attach)->SetOffsetTranslation(offsetTranslation);
            }
        }
        if (offsetRotation != 0) {
            if (DependencySupportsOffset((ObjectAttachDependency* volatile&)attach)) {
                ((ObjectAttachDependency* volatile&)attach)->SetOffsetRotation(Math::VectorUA4f(*(const Math::VectorUA4f*)offsetRotation));
            }
        }
        transformsPending = true;
        ((Object*)((char*)this - 8))->EnsureTransformsUpdated();
        if (!reusedAttachment) {
            for (unsigned int k = 0; k < emitters.size(); ++k) {
                ((std::vector<ObjectNodeEmitter*>*)&emitters)->operator[](k)->UpdateMotionFrames(true);
            }
        }
        targetObject->BindEmittersToPhysics((Object*)((char*)this - 8));
        return true;
    }

}

