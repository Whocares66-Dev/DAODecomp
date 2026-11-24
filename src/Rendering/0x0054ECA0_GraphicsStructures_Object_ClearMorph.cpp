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
    // the element range through the vector's own checked iterators
    static __forceinline T* begin(ECBase::ECDynArray<T>& children) {
        if (children.size()) return &*children.begin();
        return 0;
    }
    static __forceinline T* end(ECBase::ECDynArray<T>& children) {
        if (children.size()) return &*(children.end() - 1) + 1;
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




