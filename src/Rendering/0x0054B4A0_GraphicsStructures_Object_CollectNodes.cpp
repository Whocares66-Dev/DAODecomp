#include <vector>
template<> void std::vector<unsigned int>::push_back(const unsigned int&);
#include "GraphicsStructures/ObjectNode.h"
#include "Core/ListQueue.h"
// the queue's push_back is out of line (0x0054B3E0), as the exe calls it
template<> void std::list<unsigned int>::push_back(const unsigned int&);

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
bool GraphicsStructures::Object::CollectNodes(void* filterArg,std::vector<unsigned int>* outNodes) {
 unsigned before=outNodes->size();

 Core::ListQueue<unsigned int> queue(0);
 ObjectNode* current=rootNode;
 ObjectNode* node=current;
 while(current) {
  if(static_cast<Filter*>(filterArg)->Match(current)) outNodes->push_back((const unsigned int&)node);
  ECBase::ECDynArray<ObjectNode*>* fp=&current->children;
  ObjectNode** value=MemoryFootprint::begin(fp);
  while(value!=MemoryFootprint::end(fp)) { queue.push_back((const unsigned int&)*value); ++value; }
  current=(ObjectNode*)queue.PopFront(); node=current;
 }
 return before!=outNodes->size();
}
