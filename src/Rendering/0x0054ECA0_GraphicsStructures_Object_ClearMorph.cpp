#include <vector>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
namespace General { class SafePointer { public: SafePointer& Assign(void*); void* target; int pad; }; }
namespace Math {  }
namespace GraphicsStructures { class Morph; class ObjectNode; }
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
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 T* Begin() { if (!empty()) return &front(); return 0; }
 T* End() { if (!empty()) return &back() + 1; return 0; }
};
}
namespace GraphicsStructures {
class ObjectNode {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
 virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
 virtual void vf40(); virtual void vf44();
 virtual void UpdateBindPose(void*);
 virtual bool ApplyMorph(Morph*, int, int);
 int pad0[3];
 ECBase::ECDynArray<ObjectNode*> children;
};
class Object {
public: bool ClearMorph();
 int pad0[0x50/4]; ObjectNode* rootNode;
 int pad1[(0xe4-0x54)/4]; bool placeChanged; bool transformsPending;
 short pad2[(0x274-0xe6)/2]; Multithreading::SynchSafePointer<Morph> morphRef;
};
}
// FUNCTION: 0x0054ECA0
bool GraphicsStructures::Object::ClearMorph() {
 bool ok = true;
 Multithreading::SynchSafePointer<Morph> sp(&morphRef);
 if (!sp.target) return true;
 morphRef.Assign(0);
 transformsPending = true;
 placeChanged = true;
 Core::ListQueue<ObjectNode*> pending(0);
 ObjectNode* node = rootNode;
 while(node) {
  ok &= node->ApplyMorph(sp.Get(),0,2);
  for(ObjectNode** it = node->children.Begin(); it != node->children.End(); ++it)
   pending.push_back(*it);
  node = pending.PopFront();
 }
 rootNode->UpdateBindPose(Math::Matrix4x4f::GetIdentity());
 return ok;
}


