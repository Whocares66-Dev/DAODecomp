#include <vector>
// ObjectNode.h contains a partial Object declaration. Add the missing nonvirtual member.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); bool ClearMorph()
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor
namespace General { class SafePointer { public: SafePointer& Assign(void*); void* target; int pad; }; }

namespace GraphicsStructures { class Morph; }
namespace Multithreading {
template<class T> class SynchSafePointer : public General::SafePointer {
public:
 SynchSafePointer(const General::SafePointer*);
 ~SynchSafePointer() { Release(); }
 void Release();
 __declspec(noinline) T* Get() { return static_cast<T*>(target); }
};
}
namespace std { template<class T> class list { public: ~list() throw(); void push_back(const T&); int pad[3]; }; }
namespace Core { template<class T> class ListQueue : public std::list<T> { public: ListQueue(T); T PopFront(); T defaultValue; }; }
template<class T> struct ChildRange {
    struct Iter {
        const ObjectNodeStorage::Array<T>* c;
        T* ptr;
        __forceinline Iter(T* p, const ObjectNodeStorage::Array<T>* owner) {
            if (!(owner && owner->first <= p && p <= owner->last)) _invalid_parameter_noinfo();
            c = owner; ptr = p;
        }
        __forceinline Iter operator-(int n) const {
            Iter tmp = *this;
            if (!tmp.c) _invalid_parameter_noinfo();
            if (!(tmp.ptr - n <= tmp.c->last && tmp.ptr - n >= tmp.c->first)) _invalid_parameter_noinfo();
            tmp.ptr -= n;
            return tmp;
        }
        __forceinline T& operator*() const {
            if (!c) _invalid_parameter_noinfo();
            if (!(ptr < c->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    static __forceinline T* begin(ObjectNodeStorage::Array<T>& children) {
        T* f = children.first;
        if (f && children.size()) {
            Iter it(f, &children);
            return &*it;
        }
        return 0;
    }
    static __forceinline T* end(ObjectNodeStorage::Array<T>& children) {
        T* f = children.first;
        if (f) {
            T* l = children.last;
            if (children.size()) {
                Iter it(l, &children);
                return &*(it - 1) + 1;
            }
        }
        return 0;
    }
};
namespace GraphicsStructures {
struct ObjectMorphFields {
 int pad0[0x50 / 4];
 ObjectNode* rootNode;
 int pad54[(0xe4 - 0x54) / 4];
 bool placeChanged;
 bool transformsPending;
 short padE6[(0x274 - 0xe6) / 2];
 Multithreading::SynchSafePointer<Morph> morphRef;
};
}
// FUNCTION: 0x0054ECA0
bool GraphicsStructures::Object::ClearMorph() {
 ObjectMorphFields& fields = *reinterpret_cast<ObjectMorphFields*>(this);
 bool ok = true;
 Multithreading::SynchSafePointer<Morph> sp(&fields.morphRef);
 if (!sp.target) return true;
 fields.morphRef.Assign(0);
 fields.transformsPending = true;
 fields.placeChanged = true;
 Core::ListQueue<ObjectNode*> pending(0);
 ObjectNode* node = fields.rootNode;
 while(node) {
  ok &= node->ApplyMorph(sp.Get(),0,2);
  for(ObjectNode** it = ChildRange<ObjectNode*>::begin(node->children); it != ChildRange<ObjectNode*>::end(node->children); ++it)
   pending.push_back(*it);
  node = pending.PopFront();
 }
 fields.rootNode->UpdateBindPose(const_cast<Math::Matrix4x4f*>(&Math::Matrix4x4f::GetIdentity()));
 return ok;
}




