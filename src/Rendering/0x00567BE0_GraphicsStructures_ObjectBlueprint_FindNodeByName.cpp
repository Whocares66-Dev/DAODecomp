#include "ECBase/ECString.h"
#include <vector>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T* Begin() { return !this->empty() ? &this->front() : 0; }
    T* End() { return !this->empty() ? &this->back()+1 : 0; }
};
}


namespace std { template<class T> struct list { int pad[4]; ~list() throw(); void push_back(const T&); }; }
namespace Core { template<class T> class ListQueue : public std::list<T> { public: ListQueue(int); T PopFront(); }; }
namespace GraphicsStructures {
class ObjectNodeBlueprint { public:
 ECBase::ECString* GetName();
 int pad0[0xf8/4];
 ECBase::ECDynArray<ObjectNodeBlueprint*> children;
};
class ObjectBlueprint { public:
 int pad0[0x44/4]; ObjectNodeBlueprint* rootNodeBlueprint;
 ObjectNodeBlueprint* FindNodeByName(const ECBase::ECString& name);
};
}
// FUNCTION: 0x00567BE0
GraphicsStructures::ObjectNodeBlueprint* GraphicsStructures::ObjectBlueprint::FindNodeByName(const ECBase::ECString& name) {
 Core::ListQueue<ObjectNodeBlueprint*> queue(0);
 ObjectNodeBlueprint* node = rootNodeBlueprint;
 while(node) {
  if(node->GetName()->operator==(name)) return node;
  ECBase::ECDynArray<ObjectNodeBlueprint*>& children=node->children;
  for(ObjectNodeBlueprint** it=children.Begin(); it!=children.End(); ++it)
   queue.push_back(*it);
  node=queue.PopFront();
 }
 return 0;
}
