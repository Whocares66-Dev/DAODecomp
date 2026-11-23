#include "Physics/PhysicsObject.h"

// The node header supplies private views of these types as well.
#define ECBase NodeArrays
#define Quaternion NodeQuaternion
#define Core NodeCore
#define PhysicsObject NodePhysicsObject
#define IMemoryFootprint NodeMemoryFootprint
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); bool HasPhysicsNodes(); unsigned int GetPhysicsDescriptionNames(void*)
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor
#undef IMemoryFootprint
#undef PhysicsObject
#undef Core
#undef Quaternion
#undef ECBase

// The shape header supplies the name field used below.
#define ShapePrototype NamedShapePrototype
#define Matrix4x4f ShapeMatrix4x4f
#include "Physics/ShapePrototype.h"
#undef Matrix4x4f
#undef ShapePrototype

template<> unsigned std::vector<unsigned>::size() const;
template<class T> class iterator {
public:
    ObjectNodeStorage::Array<T>* owner;
    T* ptr;
    __forceinline iterator(T* p, ObjectNodeStorage::Array<T>* v) {
        if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
        owner=v; ptr=p;
    }
    __forceinline T& operator*() const {
        if (!owner) _invalid_parameter_noinfo();
        if (!(ptr < owner->last)) _invalid_parameter_noinfo();
        return *ptr;
    }
    __forceinline iterator& operator+=(int n) {
        if (!owner) _invalid_parameter_noinfo();
        if (!(ptr+n <= owner->last && ptr+n >= owner->first)) _invalid_parameter_noinfo();
        ptr+=n; return *this;
    }
    __forceinline iterator operator-(int n) const { iterator t=*this; t+=-n; return t; }
};
template<class T> __forceinline unsigned count(ObjectNodeStorage::Array<T>* v) {
    unsigned n = 0;
    if (v->first) n = unsigned(v->last - v->first);
    return n;
}
template<class T> __forceinline T& entryAt(ObjectNodeStorage::Array<T>* entries, unsigned i) {
    if (i < count(entries)) {
        T*& p = entries->first;
        return p[i];
    }
    return std::vector<T>::s_default;
}
// FUNCTION: 0x0054DB60
unsigned int GraphicsStructures::Object::GetPhysicsDescriptionNames(void* outNames)
{
    ObjectNodeStorage::Array<ObjectNodeStorage::WideString>* out = (ObjectNodeStorage::Array<ObjectNodeStorage::WideString>*)outNames;
    ((Object*)((char*)this - 0xC))->HasPhysicsNodes();
    ObjectNodeStorage::Array<ObjectNode*>* vec = reinterpret_cast<ObjectNodeStorage::Array<ObjectNode*>*>((char*)this + 0xA4);
    ObjectNode** cur; if (count(vec)) cur = &*iterator<ObjectNode*>(vec->first, vec); else cur = 0;
    for (;;) {
        ObjectNode** endp = count(vec) ? &*(iterator<ObjectNode*>(vec->last, vec)-1)+1 : 0;
        if (cur == endp) break;
        ObjectNodeStorage::Array<unsigned int>* shapes = reinterpret_cast<ObjectNodeStorage::Array<unsigned>*>((char*)(*cur)->blueprint->physicsDescription + 4);
        for (unsigned int i = 0; i < reinterpret_cast<const std::vector<unsigned>*>(shapes)->size(); ++i) {
            ObjectNodeStorage::Array<Physics::ShapePrototype*>* entries = reinterpret_cast<ObjectNodeStorage::Array<Physics::ShapePrototype*>*>(shapes);
            Physics::ShapePrototype* shape = entryAt(entries, i);
            out->push_back(reinterpret_cast<const Physics::NamedShapePrototype*>(shape)->name8);
        }
        cur = cur + 1;
    }
    if (!out->first) return 0;
    return (unsigned int)((int)((char*)out->last - (char*)out->first) / 0x1c);
}



