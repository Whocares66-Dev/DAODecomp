void __cdecl operator delete(void*);
extern "C" void __cdecl _invalid_parameter_noinfo();
class Core {
public:
 template<class T> struct ListQueue { int unk0, unk4, count, unkC; ListQueue(unsigned); ListQueue(const ListQueue&); };
 template<class T> void ListRemoveValue(T*);
};
namespace std {
 template<class T> class list { public: int unk0, unk4, count, unkC; ~list() throw(); };
 template<class K,class V> class _Tree {
 public:
  struct Node { Node *left,*parent,*right; K key; V value; bool color, nil; };
  struct const_iterator {
   _Tree* owner; Node* node;
   const_iterator() : owner(0),node(0) {}
   const_iterator(Node* n,_Tree* t) : node(n) { if(!t) _invalid_parameter_noinfo(); owner=t; }
   __declspec(noinline) void _Inc() {
    if(!owner) _invalid_parameter_noinfo();
    if(node->nil) _invalid_parameter_noinfo();
    else if(!node->right->nil) { node=node->right; while(!node->left->nil) node=node->left; }
    else { Node* p; while(!(p=node->parent)->nil && node==p->right) node=p; node=p; }
   }
   __forceinline Node* get() const { if(!owner) _invalid_parameter_noinfo(); if(node==owner->head) _invalid_parameter_noinfo(); return node; }
  };
  int unk0; Node* head; unsigned count;
  const_iterator erase(const_iterator,const_iterator);
  ~_Tree() throw() { erase(begin(),end()); operator delete(head); }
  const_iterator begin() { return const_iterator(head->left,this); }
  const_iterator end() { return const_iterator(head,this); }
 };
 template<class K,class V> class map : public _Tree<K,V> {
 public:
  K defaultKey; V defaultValue;
  map(Core::ListQueue<unsigned>);
  V& operator[](const K&);
  const_iterator erase(const_iterator);
  bool empty() const { return count==0; }
  struct iterator {
   const_iterator iter; bool valid;
   __forceinline iterator() : valid(false) {}
   __forceinline operator bool() const { return valid; }
  };
  __forceinline bool first(iterator& i) { if(empty()) { i.valid=false; return false; } i.iter=begin(); i.valid=true; return true; }
  __forceinline V& value(iterator i) { if(i.valid) return i.iter.get()->value; return defaultValue; }
  __forceinline K& key(const iterator& i) { if(i.valid) return i.iter.get()->key; return defaultKey; }
  __forceinline void next(iterator& i) { if(i.valid) { i.iter._Inc(); _Tree* p=i.iter.owner; Node* endNode=head; if(!p || p!=this) _invalid_parameter_noinfo(); if(i.iter.node==endNode) i.valid=false; } }

  __forceinline K findFree(iterator& i) { for(;i;next(i)) { if(!value(i).count) return key(i); } return 0; }

 };
 template<class T> struct vector {
  int unk0; T* begin; T* end; T* capacity;
  __forceinline unsigned size() const { return begin==0 ? 0 : (unsigned)(end-begin); }
  __forceinline T& operator[](unsigned i) { if(!(i<size())) _invalid_parameter_noinfo(); return begin[i]; }
 };
}
namespace EC { namespace Cutscene { class Actor { public: int pad0[9]; bool master; void CollectDependencies(void*); }; } }
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: static T s_default; __forceinline T& operator[](unsigned i) { if(i<size()) return std::vector<T>::operator[](i); return s_default; } void RemoveAt(unsigned); void InsertAt(const T&, unsigned); }; }
class CutscenePlayer { public: struct ActorDependencyList : public std::list<unsigned> {}; int pad0[0x1c8/4]; ECBase::ECDynArray<EC::Cutscene::Actor*> actors; void SortActors(); };
// FUNCTION: 0x007E2D70
void CutscenePlayer::SortActors() {
 typedef std::map<unsigned,ActorDependencyList> Map;
 unsigned output;
 Map dependencies((Core::ListQueue<unsigned>(0)));
 unsigned i;
 for(i=0;i<actors.size();++i) { EC::Cutscene::Actor* actor=actors[i]; unsigned key=(unsigned)actor; actor->CollectDependencies(&dependencies[key]); }
 output=0;
 while(!dependencies.empty()) {
  Map::iterator it; dependencies.first(it);
  unsigned selected; unsigned key;
  for(;;) { if(!dependencies.value(it).count) { selected=dependencies.key(it); key=selected; break; } dependencies.next(it); if(!it) goto fallback; }
  if(!selected) { fallback: dependencies.first(it); selected=dependencies.key(it); key=selected; }
  EC::Cutscene::Actor* actor=(EC::Cutscene::Actor*)selected;
  actors[output++]=actor;
  if(it) dependencies.erase(it.iter);
  for(dependencies.first(it);it;dependencies.next(it)) ((Core*)&dependencies.value(it))->ListRemoveValue(&key);
 }
 for(i=0;i<actors.size();++i) if(actors[i]->master) { EC::Cutscene::Actor* actor=actors[i]; actors.RemoveAt(i); actors.InsertAt(actor,0); break; }
}
