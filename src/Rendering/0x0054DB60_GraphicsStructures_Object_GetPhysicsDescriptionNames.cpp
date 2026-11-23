// ObjectNode supplies placement new and has its own declarations of three shared types.
#define _Insert_n(a,b,c) _Insert_n(a,b,c); static T s_default
#define wstring NodeWideString
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); bool HasPhysicsNodes(); unsigned int GetPhysicsDescriptionNames(void*)
#define IMemoryFootprint ObjectNodeMemoryFootprint
#include "GraphicsStructures/ObjectNode.h"
#undef IMemoryFootprint
#undef ReleaseNodePhysicsActor
#undef wstring
#undef _Insert_n

#define __PLACEMENT_NEW_INLINE
#define Matrix4x4f ShapeMatrix4x4f
#include "Physics/ShapePrototype.h"
#undef Matrix4x4f

template<> unsigned std::vector<unsigned>::size() const;
    template<class T> class iterator {
    public:
        std::vector<T>* owner;
        T* ptr;
        __forceinline iterator(T* p, std::vector<T>* v) {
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
template<class T> __forceinline unsigned count(std::vector<T>* v) {
    unsigned n = 0;
    if (v->first) n = unsigned(v->last - v->first);
    return n;
}
template<class T> __forceinline T& entryAt(std::vector<T>* entries, unsigned i) {
    if (i < count(entries)) {
        T*& p = entries->first;
        return p[i];
    }
    return std::vector<T>::s_default;
}
// FUNCTION: 0x0054DB60
unsigned int GraphicsStructures::Object::GetPhysicsDescriptionNames(void* outNames)
{
    std::vector<std::wstring>* out = (std::vector<std::wstring>*)outNames;
    ((Object*)((char*)this - 0xC))->HasPhysicsNodes();
    std::vector<ObjectNode*>* vec = reinterpret_cast<std::vector<ObjectNode*>*>((char*)this + 0xA4);
    ObjectNode** cur; if (count(vec)) cur = &*iterator<ObjectNode*>(vec->first, vec); else cur = 0;
    for (;;) {
        ObjectNode** endp = count(vec) ? &*(iterator<ObjectNode*>(vec->last, vec)-1)+1 : 0;
        if (cur == endp) break;
        std::vector<unsigned int>* shapes = reinterpret_cast<std::vector<unsigned>*>((char*)(*cur)->blueprint->physicsDescription + 4);
        for (unsigned int i = 0; i < shapes->size(); ++i) {
            std::vector<Physics::ShapePrototype*>* entries = reinterpret_cast<std::vector<Physics::ShapePrototype*>*>(shapes);
            Physics::ShapePrototype* shape = entryAt(entries, i);
            out->push_back(shape->name8);
        }
        cur = cur + 1;
    }
    if (!out->first) return 0;
    return (unsigned int)((int)((char*)out->last - (char*)out->first) / 0x1c);
}



