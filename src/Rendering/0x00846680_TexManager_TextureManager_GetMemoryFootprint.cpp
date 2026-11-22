// Texture.h embeds an older 32-byte mutex declaration in the texture layout.
#define Mutex TextureLayoutMutex
#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#undef Mutex
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std { class wstring { public: unsigned unk0; wchar_t buffer[8]; unsigned size,capacity; __forceinline unsigned length() const { return size; } }; }
extern std::wstring g_defaultMissingTextureName;
namespace SmartData { class Attribute { public: int Get(); }; }
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
 T* object; unsigned char weak;
 T* Deref() const;
 void Release();
 ~SynchSafePointer() { Release(); }
};
}
namespace std {
template<class K,class V> struct _Tree {
 struct _Node { _Node* left; _Node* parent; _Node* right; K key; V second; };
 __forceinline _Node*& _Lmost() const { return head->left; }
 int unk0; _Node* head; unsigned count;
};
template<class Tree> class _Tree_const_iterator {
public:
 const Tree* owner;
 typename Tree::_Node* ptr;
 __forceinline _Tree_const_iterator() : owner(0),ptr(0) {}
 __forceinline _Tree_const_iterator(const Tree* c,typename Tree::_Node* p) : owner(c),ptr(p) {}
 __declspec(noalias) void _Inc();
 __forceinline typename Tree::_Node* operator->() const {
  const Tree* c=owner;
  typename Tree::_Node* p=ptr;
  if(!c) _invalid_parameter_noinfo();
  if(p==c->head) _invalid_parameter_noinfo();
  return p;
 }
 __forceinline bool operator==(const _Tree_const_iterator& other) const {
  const Tree* c=owner;
  typename Tree::_Node* end=other.ptr;
  if(!c || c!=other.owner) _invalid_parameter_noinfo();
  return ptr==end;
 }
};
}
namespace Core {
template<class K,class V> class Map {
public:
 typedef std::_Tree<K,V> Tree;
 typedef std::_Tree_const_iterator<Tree> CIt;
 struct Iterator { CIt it; bool valid; };
 __forceinline void Begin(Iterator& i) const {
  if(entries.count==0) i.valid=false;
  else { i.it=CIt(&entries,entries._Lmost()); i.valid=true; }
 }
 __forceinline const K& Key(const Iterator& i) const { return i.valid ? i.it->key : defaultKey; }
 __forceinline const V& Value(const Iterator& i) const { return i.valid ? i.it->second : defaultValue; }
 __forceinline void Next(Iterator& i) const {
  if(i.valid) { i.it._Inc(); if(i.it==CIt(&entries,entries.head)) i.valid=false; }
 }
 Tree entries;
 K defaultKey;
 V defaultValue;
};
}
namespace TexManager {
class TextureManager : public Graphics::IMemoryFootprint {
public:
 typedef Multithreading::SynchSafePointer<Graphics::Texture> TexturePtr;
 typedef Core::Map<std::wstring,TexturePtr> TextureMap;
 TextureMap map04,map34;
 int pad64[(0xb0-0x64)/4]; Multithreading::Mutex mutexB0;
 TexturePtr Load(const std::wstring&,int,unsigned char);
 virtual void GetMemoryFootprint(int*,int*);
};
}
// FUNCTION: 0x00846680
void TexManager::TextureManager::GetMemoryFootprint(int* outA,int* outB) {
 Multithreading::ScopedLock lock(&mutexB0,true);
 *outA=0; *outB=0;
 TexturePtr missing=Load(g_defaultMissingTextureName,1,0);
 int attr=((SmartData::Attribute*)missing.Deref())->Get();
 unsigned char found=0;
 int x,y;
 TextureMap::Iterator i;
 for(map04.Begin(i);i.valid;map04.Next(i)) {
  *outA+=map04.Key(i).length()*2;
  const TexturePtr& ptr=map04.Value(i);
  if(ptr.object) {
   if(((SmartData::Attribute*)ptr.Deref())->Get()==attr) {
    if(found==1) continue;
    found=1;
   }
   ptr.Deref()->GetMemoryFootprint(&x,&y);
   *outA+=x; *outB+=y;
  }
 }
 for(map34.Begin(i);i.valid;) {
  *outA+=map04.Key(i).length()*2;
  const TexturePtr& ptr=map34.Value(i);
  if(ptr.object) {
   if(((SmartData::Attribute*)ptr.Deref())->Get()==attr) {
    if(found==1) { map04.Next(i); continue; }
    found=1;
   }
   ptr.Deref()->GetMemoryFootprint(&x,&y);
   *outA+=x; *outB+=y;
  }
  map34.Next(i);
 }
}

