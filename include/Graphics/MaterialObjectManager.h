#pragma once
// Callers that include MaterialManager first already have its shared base and lock.
#pragma push_macro("IMemoryFootprint")
#pragma push_macro("Mutex")
#pragma push_macro("ScopedLock")
#pragma push_macro("Multithreading")
#if defined(IMemoryFootprint) && (defined(Mutex) || defined(Multithreading))
#undef IMemoryFootprint
#undef Multithreading
#endif
#undef Mutex
#undef ScopedLock
#include "Graphics/IMemoryFootprint.h"
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
#pragma push_macro("_interlockedbittestandset")
#pragma push_macro("_interlockedbittestandreset")
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "Multithreading/Mutex.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "dao_vc8_intrin.h"
#pragma pop_macro("_interlockedbittestandreset")
#pragma pop_macro("_interlockedbittestandset")
#include "Multithreading/ScopedLock.h"
#include "SafePointerNameMap.h"
namespace Graphics { typedef Multithreading::Mutex MaterialObjectManagerLock; }
#pragma pop_macro("Multithreading")
namespace std {
class wstring { public: unsigned unk0; wchar_t buffer[8]; union { unsigned size; unsigned length; }; unsigned capacity; wstring(const wstring&); ~wstring(); wstring& operator=(const wstring&); wstring substr(unsigned, unsigned) const; wstring operator+(const wchar_t*) const; };
}
namespace ECBase { class ECString; }
namespace Graphics { class MaterialObject : public IMemoryFootprint { public: void Load(); }; }
class RefHandle { public: Graphics::MaterialObject* target; Graphics::MaterialObject* Get() const; };
namespace General { class SafePointer { public: void* target; unsigned char weak; SafePointer& Assign(void*); }; }
namespace Multithreading {
class ResourceHandleBase { public: void* target; char weak; void operator=(const ResourceHandleBase*); };
template<class T> class SynchSafePointer : public General::SafePointer { public:
 SynchSafePointer(void*); SynchSafePointer(int); SynchSafePointer(const SynchSafePointer&); ~SynchSafePointer() { Release(); }
 void Release(); void CommitReference(); void MakeWeak();
 __forceinline void assign(const SynchSafePointer& o) { ((ResourceHandleBase*)this)->operator=((const ResourceHandleBase*)&o); }
};
}
namespace std {
template<class K, class V> class _Tree_const_iterator;
template<class K> struct TreeKey { typedef K type; };
struct IntTreeKey { int data[7]; };
template<> struct TreeKey<int> { typedef IntTreeKey type; };
template<class K, class V> class _Tree { public:
 struct Node { Node* left; Node* parent; Node* right; typename TreeKey<K>::type key; V value; };
 _Tree(Multithreading::SynchSafePointer<int>); ~_Tree(); void _Erase(Node*);
 int pad0; Node* head; unsigned size;
 __forceinline _Tree_const_iterator<K,V> end() { _Tree_const_iterator<K,V> r; r.container=this; r.node=head; return r; }
};
template<class K, class V=void> class _Tree_const_iterator { public: _Tree<K,V>* container; typename _Tree<K,V>::Node* node; void _Inc(); };
template<> class _Tree_const_iterator<int,void> { public: _Tree<int,RefHandle>* volatile _Mytree; _Tree<int,RefHandle>::Node* _Ptr; void _Inc(); };
}

struct PlainWString { int unk00[5]; unsigned length; unsigned capacity; };
namespace Graphics {
class MaterialObjectManager : public IMemoryFootprint { public:
 virtual ~MaterialObjectManager(); virtual void GetMemoryFootprint(int*, int*);
 static int* GetDefaultMaterialName(); void ReloadAll();
 Multithreading::SynchSafePointer<int> Find(void*); static Multithreading::SynchSafePointer<int> __stdcall Load(const ECBase::ECString*);
 void Clear(); MaterialObjectManager(); static MaterialObjectManager* Get(); void Register(void*);
 Multithreading::SynchSafePointer<int> Load(void*); Multithreading::SynchSafePointer<int> GetObject(void*); void* CreateInstance(void*);
 std::_Tree<int,RefHandle> IMemoryFootprint_data;
 PlainWString unk10; RefHandle unk2C; int unk30; MaterialObjectManagerLock mutex;
}; }
#pragma pop_macro("Mutex")
#pragma pop_macro("ScopedLock")
#pragma pop_macro("IMemoryFootprint")
