class GLock { public: void Lock(); void Unlock(); char data[0x14]; };
struct KeyInterface { virtual void f0(); virtual void f1(); virtual void Release(int); virtual void f3(); virtual unsigned Hash(int); };
struct Key { KeyInterface* iface; int value; };
struct Resource { virtual void f0(); virtual Key* GetKey(Key*); };
struct Entry { int a; Resource* resource; int c,d; };
struct Table { int a; unsigned mask; char pad[8]; Entry entries[1]; };
struct TableHolder { Table* table; int FUN_0090B250(Key*, int); void FUN_0090B410(Key*); };

__forceinline Entry* Find(TableHolder* h, Key* p) {
 if (h->table) {
  unsigned hash = p->iface ? p->iface->Hash(p->value) : 0;
  unsigned mask = h->table->mask; mask &= hash; int index = h->FUN_0090B250(p, mask);
  if (index >= 0) return &h->table->entries[index];
 }
 return 0;
}
class GFxResourceWeakLib { public: char pad[0x14]; GLock lock; TableHolder holder; void FUN_0090C100(Resource*); };
// Removes the matching resource from the weak library table.
// FUNCTION: 0x0090C100
void GFxResourceWeakLib::FUN_0090C100(Resource* resource) {
 lock.Lock();
 Key key;
 Key* p = resource->GetKey(&key);
 Entry* entry = Find(&holder, p);
 if (key.iface) key.iface->Release(key.value);
 if (entry && !entry->a && entry->resource == resource) {
  p = resource->GetKey(&key);
  holder.FUN_0090B410(p);
  if (key.iface) key.iface->Release(key.value);
 }
 lock.Unlock();
}




