void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 int pad0; T* first; T* last; T* limit;
 void push_back(const T&);
 unsigned size() const { if (first == 0) return 0; return unsigned(last-first); }
};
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
 int unk0; ObjectNode** first; ObjectNode** last;
 unsigned size() const { if (first == 0) return 0; return unsigned(last-first); }
 struct iterator {
  MemoryFootprint* owner;
  ObjectNode** ptr;
  iterator(ObjectNode** p, MemoryFootprint* c) : owner(c), ptr(p) {}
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
 __forceinline iterator checkedBegin() {
  ObjectNode** p=first;
  if (p>last) _invalid_parameter_noinfo();
  return iterator(p,this);
 }
 __forceinline iterator checkedEnd() {
  ObjectNode** p=last;
  if (first>p) _invalid_parameter_noinfo();
  return iterator(p,this);
 }
 __forceinline ObjectNode** begin() {
  if (size()>0) return &*checkedBegin();
  return 0;
 }
 __forceinline ObjectNode** end() {
  if (size()>0) return &*(checkedEnd()-1)+1;
  return 0;
 }
};
class ObjectNode { public: int pad0[4]; MemoryFootprint IMemoryFootprint_data; };
class Object { public: int pad0[0x58/4]; ObjectNode* rootNode; bool CollectNodes(Filter*,std::vector<unsigned int>*); };
}
// FUNCTION: 0x0054B4A0
bool GraphicsStructures::Object::CollectNodes(Filter* filter,std::vector<unsigned int>* outNodes) {
 unsigned before=outNodes->size();

 Core::ListQueue<unsigned int> queue(0);
 ObjectNode* current=rootNode;
 ObjectNode* node=current;
 while(current) {
  if(filter->Match(current)) outNodes->push_back((const unsigned int&)node);
  MemoryFootprint* fp=&current->IMemoryFootprint_data;
  ObjectNode** value=fp->begin();
  while(value!=fp->end()) { queue.push_back((const unsigned int&)*value); ++value; }
  current=(ObjectNode*)queue.PopFront(); node=current;
 }
 return before!=outNodes->size();
}
