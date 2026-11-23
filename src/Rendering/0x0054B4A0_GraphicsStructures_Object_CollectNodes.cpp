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
 struct iterator {
  ObjectNodeStorage::Array<ObjectNode*>* owner;
  ObjectNode** ptr;
  iterator(ObjectNode** p, ObjectNodeStorage::Array<ObjectNode*>* c) : owner(c), ptr(p) {}
  ObjectNode*& operator*() const {
   if (ptr>=owner->last) _invalid_parameter_noinfo();
   return *ptr;
  }
  iterator& operator+=(int off) {
   if (ptr+off>owner->last || ptr+off<owner->first) _invalid_parameter_noinfo();
   ptr+=off;
   return *this;
  }
  iterator& operator-=(int off) { return *this += -off; }
  iterator operator-(int off) const { iterator tmp=*this; return tmp-=off; }
 };
 static __forceinline iterator checkedBegin(ObjectNodeStorage::Array<ObjectNode*>* c) {
  ObjectNode** p=c->first;
  if (p>c->last) _invalid_parameter_noinfo();
  return iterator(p,c);
 }
 static __forceinline iterator checkedEnd(ObjectNodeStorage::Array<ObjectNode*>* c) {
  ObjectNode** p=c->last;
  if (c->first>p) _invalid_parameter_noinfo();
  return iterator(p,c);
 }
 static __forceinline ObjectNode** begin(ObjectNodeStorage::Array<ObjectNode*>* c) {
  if (c->size()>0) return &*checkedBegin(c);
  return 0;
 }
 static __forceinline ObjectNode** end(ObjectNodeStorage::Array<ObjectNode*>* c) {
  if (c->size()>0) return &*(checkedEnd(c)-1)+1;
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
  ObjectNodeStorage::Array<ObjectNode*>* fp=&current->children;
  ObjectNode** value=MemoryFootprint::begin(fp);
  while(value!=MemoryFootprint::end(fp)) { queue.push_back((const unsigned int&)*value); ++value; }
  current=(ObjectNode*)queue.PopFront(); node=current;
 }
 return before!=outNodes->size();
}
