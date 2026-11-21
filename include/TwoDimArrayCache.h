#pragma once
#define list real_list
#include <list>
#undef list
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct MapInsertResult { int a,b,c; };
template<class V> struct EntryKeyPair { unsigned int key; V entry; };
struct MapEntry;
namespace std {
template<class T> struct list { ~list() throw(); void _Tidy() throw(); int pad[4]; T& front(); void push_back(const T&); };
template<> struct list<MapEntry> { void _Tidy() throw(); ~list() throw() { _Tidy(); } int pad[4]; };
template<class K, class V> struct map {
 int pad; list<MapEntry> data; V* find_or_default(const K*); void FUN_004E07B0(unsigned int); MapInsertResult FUN_004E0050(const EntryKeyPair<V>*);
}; }
namespace Core { template<class T> class ListQueue : public std::list<T> { public:
 unsigned int GetDword_0x8(); T PopFront(); template<class U> void ListRemoveValue(U*);
}; }
class TwoDimArrayCache {
public:
 class Entry { public:
  virtual ~Entry(); virtual void Load();
  union { unsigned int key; int pad4; };
  union { unsigned int referenceCount; unsigned int refCount; };
  void Reset(); __forceinline unsigned int GetReferenceCount() const { return referenceCount; }
  void Destroy(int flags) { delete this; }
 };
 virtual Entry* CreateEntry() = 0;
 virtual ~TwoDimArrayCache();
 void* GetEntry(volatile unsigned int key); void* AddReference(unsigned int key); void ReleaseReference(unsigned int key); void DeleteEntries();
 unsigned int entryLimit;
 Core::ListQueue<Entry*> entryList;
 std::map<unsigned int, Entry*> entryMap;
 void* field2C; unsigned int field30, field34;
};
typedef TwoDimArrayCache::Entry TwoDimArrayCache_Entry;
