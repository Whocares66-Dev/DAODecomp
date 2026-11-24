#include <vector>
template<> void std::vector<unsigned int>::push_back(const unsigned int&);
class Filter;
// Supply the omitted nonvirtual member without changing Object's layout.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); bool CollectNodes(::Filter*,std::vector<unsigned int>*)
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor
namespace std {
template<class T> class list {
public:
 list(int); int pad0[4]; void push_back(const T&); ~list() throw();
};
}
namespace Core {
template<class T> class ListQueue : public std::list<T> {
public:
 ListQueue(int);
 T PopFront();
};
}
namespace GraphicsStructures { class ObjectNode; }
class Filter { public: virtual void vf0(); virtual bool Match(GraphicsStructures::ObjectNode*); };
namespace GraphicsStructures {
struct MemoryFootprint {
 // the element range through the vector's own checked iterators
 static __forceinline ObjectNode** begin(ECBase::ECDynArray<ObjectNode*>* c) {
  if (c->size()>0) return &*c->begin();
  return 0;
 }
 static __forceinline ObjectNode** end(ECBase::ECDynArray<ObjectNode*>* c) {
  if (c->size()>0) return &*(c->end()-1)+1;
  return 0;
 }
};
}
// FUNCTION: 0x0054B4A0
bool GraphicsStructures::Object::CollectNodes(Filter* filter,std::vector<unsigned int>* outNodes) {
 unsigned before=outNodes->size();

 Core::ListQueue<unsigned int> queue(0);
 ObjectNode* current=reinterpret_cast<ObjectNode*>(pad30[(0x58-0x30)/4]);
 ObjectNode* node=current;
 while(current) {
  if(filter->Match(current)) outNodes->push_back((const unsigned int&)node);
  ECBase::ECDynArray<ObjectNode*>* fp=&current->children;
  ObjectNode** value=MemoryFootprint::begin(fp);
  while(value!=MemoryFootprint::end(fp)) { queue.push_back((const unsigned int&)*value); ++value; }
  current=(ObjectNode*)queue.PopFront(); node=current;
 }
 return before!=outNodes->size();
}
