#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "Multithreading/SynchSafePointerListBase.h"
#include "Graphics/IMemoryFootprint.h"
void __cdecl _invalid_parameter_noinfo();
class Stub { public: int unk0[2]; void** first; void** last; __declspec(noinline) int GetVectorByteSize_0x8(); };
int Stub::GetVectorByteSize_0x8() { if (first == 0) return 0; return (last-first)*4; }
namespace ECBase {
class ECString {public: int pad[5]; int len; int pad2;};
template<> class ECDynArray<ECString> { public:
 static ECString s_default;
 int unk0; ECString* volatile first; ECString* last; ECString* end;
 __forceinline unsigned size() const { ECString* f=first; return f == 0 ? 0u : (unsigned)(last-f); }
 __forceinline ECString& operator[](unsigned i) const {
   ECString* f=first;
   unsigned n=f ? last-f : 0;
   if (i<n) { ECString* item=first+i; _ReadWriteBarrier(); return *item; }
   _ReadWriteBarrier(); return s_default;
 }
};
}
namespace std {
template<class A, class B> struct pair { A first; B second; pair() : first(), second() {} };
struct _Container_base {};
struct _Iterator_base { const _Container_base* owner; _Iterator_base() : owner(0) {} };
template<class T> class list : public _Container_base {
public:
 struct _Node { _Node* next; _Node* prev; T value; };
 struct iterator : _Iterator_base {
  _Node* node;
  iterator() : node(0) {}
  iterator(_Node* n, const list* p) : node(n) { if (!p) _invalid_parameter_noinfo(); owner=p; }
  __forceinline T& operator*() const { if (!owner) _invalid_parameter_noinfo(); if (node == ((const list*)owner)->head) _invalid_parameter_noinfo(); return node->value; }
  __forceinline T* operator->() const { return &**this; }
  __forceinline iterator& operator++() { if (!owner) _invalid_parameter_noinfo(); if (node == ((const list*)owner)->head) _invalid_parameter_noinfo(); node=node->next; return *this; }
  __forceinline bool operator!=(const iterator& other) const { if (!(owner && owner == other.owner)) _invalid_parameter_noinfo(); return node != other.node; }
 };
 int unk0; _Node* head; unsigned size_;
 __forceinline iterator begin() { return iterator(head->next, this); }
 __forceinline iterator end() { return iterator(head, this); }
 __forceinline bool empty() const { return size_ == 0; }
};
}
template<class V> class StringMap {
public:
 typedef std::list<std::pair<const ECBase::ECString,V> > List;
 typedef std::pair<typename List::iterator,bool> Position;
 int pred; List nodes; int pad10[6]; ECBase::ECString defaultName; V defaultValue;
 __forceinline Position FirstPosition() { Position pos; if (!nodes.empty()) { pos.first=nodes.begin(); pos.second=true; } return pos; }
 __forceinline V& GetValueOrDefault(const Position& pos) { if (pos.second) return pos.first->second; return defaultValue; }
 __forceinline const ECBase::ECString& GetKey(const Position& pos) { if (pos.second) return pos.first->first; return defaultName; }
 __forceinline void Next(Position& pos) { if (pos.second) { ++pos.first; if (!(pos.first != nodes.end())) pos.second=false; } }
};
namespace Multithreading { template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {}; }
namespace GraphicsStructures {
class Morph : public virtual Multithreading::SynchSafePointerList<Morph> { public:
 class NodeInfo : public Graphics::IMemoryFootprint { public: virtual ~NodeInfo(); virtual void GetMemoryFootprint(int*,int*); int pad[8]; };
 virtual ~Morph(); virtual void GetMemoryFootprint(int*,int*);
 int pad1[5]; int unk1C; int pad2[1];
 StringMap<NodeInfo> info;
 int unk8C; ECBase::ECDynArray<ECBase::ECString> v90, vA0;
}; }
// FUNCTION: 0x00569CD0
void GraphicsStructures::Morph::GetMemoryFootprint(int* a,int* volatile b) {
 int* pa = a; *a=0; *b=0;
 int disp = *(int*)(*(char**)((char*)this+4)+4); Stub* s=(Stub*)((char*)this+4+disp);
 *pa += s->GetVectorByteSize_0x8()+0x180; *pa += unk1C*2;
 a=0; int localB=0;
 StringMap<NodeInfo>::Position pos=info.FirstPosition();
 while (pos.second) {
  info.GetValueOrDefault(pos).GetMemoryFootprint((int*)&a,&localB);
  *pa += (int)a + info.GetKey(pos).len*2;
  *(int*&)b += localB;
  info.Next(pos);
 }

 unsigned cnt=v90.size();
 for (unsigned i=0; i<cnt; ++i) *pa += v90[i].len*2;
 cnt=vA0.size();
 for (unsigned i=0; i<cnt; ++i) *pa += vA0[i].len*2;
}
