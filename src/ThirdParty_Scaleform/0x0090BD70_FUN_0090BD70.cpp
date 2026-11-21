class GRefCountBaseImpl { public: virtual ~GRefCountBaseImpl() throw(); char pad[16]; };
class GLock { public: char pad[20]; ~GLock() throw(); void Lock(); void Unlock(); };
namespace GMemory { void __stdcall Free(void*); }
struct Resource { char pad[8]; void* unk8; };
struct Entry { int key; int unk4; int unk8; Resource* value; };
struct Table { int unk0; unsigned size; Entry entries[1]; };
struct Iterator {
 Table** table; unsigned index;
 __forceinline Iterator(Table** t, unsigned i) : table(t), index(i) {}
 static __forceinline Iterator begin(Table** t) {
  Table* data=*t;
  if (!data) return Iterator((Table**)data,0);
  unsigned n=data->size; unsigned i=0; Entry* p=data->entries;
  do { if(p->key != -2) break; ++i; ++p; } while(i<=n);
  return Iterator(t,i);
 }
 __forceinline bool valid() { return table && *table && index <= (*table)->size; }
 __forceinline void next() { Table* t = *table; unsigned n = t->size; if (index <= n) { ++index; while (index <= n && t->entries[index].key == -2) ++index; } }
};
__forceinline void clearRefs(Iterator it) { while (it.valid()) { it.table[0]->entries[it.index].value->unk8 = 0; it.next(); } }
class GFxResourceWeakLib : public GRefCountBaseImpl {
public: GLock lock; Table* table; virtual ~GFxResourceWeakLib() throw();
};
// Clears the weak-library references and releases its table.
// FUNCTION: 0x0090BD70
GFxResourceWeakLib::~GFxResourceWeakLib() throw() {
 lock.Lock();
 clearRefs(Iterator::begin(&table));
 lock.Unlock();
 if (table) {
  unsigned size=table->size;
  for(unsigned i=0;i<=size;++i) { if(table->entries[i].key != -2) table->entries[i].key=-2; }
  GMemory::Free(table); table = 0;
 }
}





