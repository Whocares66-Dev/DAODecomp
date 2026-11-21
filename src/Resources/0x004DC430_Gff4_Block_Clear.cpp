#include <map>
void __cdecl operator_delete(void*);
template<class K,class V> class Map {
public:
 typedef std::map<K,V> Tree;
 Tree tree;
 struct Iterator {
  typename Tree::iterator it;
  bool valid;
  Iterator() {}
 };
 __forceinline Iterator Begin() {
  bool nonempty = tree.size()!=0;
  Iterator r;
  
  if(nonempty) { r.it=tree.begin(); r.valid=true; } else r.valid=false;
  return r;
 }
};
namespace Gff4 { class File; class Block {
public:
 File* file; unsigned typeWord; void* data; unsigned size; void* buffer;
 Map<unsigned,Block*>* children;
 void Clear();
}; }
typedef std::map<unsigned,Gff4::Block*>::const_iterator BlockConstIterator;
template<> __declspec(noinline) BlockConstIterator& BlockConstIterator::operator++() { _Inc(); return *this; }
// FUNCTION: 0x004DC430
void Gff4::Block::Clear() {
 if(children) {
  Map<unsigned,Block*>::Iterator i = children->Begin();
  if(i.valid) {
   for(;;) {
    bool cur=i.valid;
    Block** base=(Block**)children;
    if(cur) base=&i.it->second; else base+=4;
    Block* child=*base;
    if(child) { child->Clear(); operator_delete(child); }
    std::map<unsigned,Block*>* t=&children->tree;
    if(!cur) break;
    ++i.it;
    if(i.it==t->end() || !i.valid) break;
   }
  }
  delete children;
  children=0;
 }
 operator_delete(buffer); buffer=0; data=0;
}
