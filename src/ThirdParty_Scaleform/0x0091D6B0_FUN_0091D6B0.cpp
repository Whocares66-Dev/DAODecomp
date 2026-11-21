struct GLock { void Lock(); void Unlock(); };
struct StringData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct HashEntry { StringData* value; };
struct HashData { int unk0; unsigned mask; };
struct GHash { HashData* table; int FUN_00918A20(StringData***, unsigned); };
struct HashTable { HashData* table; void FUN_0091D220(HashEntry*, unsigned char*); void FUN_00918EF0(); };
struct Node { char pad[12]; HashEntry entry; int unk10; unsigned index; Node* next; };
struct NodeList { Node* head; };
struct Inner { char pad[0xa8]; NodeList list; };
struct Mid { char pad[0x1c]; Inner* inner; };
struct Owner { char pad[0x10]; Mid* mid; char pad14[0x2c]; void** items; unsigned count; int unk48; GLock lock; };
struct GFxMovieDefImpl;
struct Callback { virtual void unused(); virtual void visit(GFxMovieDefImpl*, void*, const unsigned char*); };
struct GFxMovieDefImpl { char pad[0x1c]; Owner* owner; void FUN_0091D6B0(Callback*); };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct HashArgs { unsigned length; const unsigned char* text; };
__forceinline unsigned Hash(HashArgs a) { return FUN_0090F100(a.text, a.length, 0x1505); }
__forceinline Node* First(NodeList* list) { return list->head; }
// Visits each distinct named resource in the movie's list.
// FUNCTION: 0x0091D6B0
void GFxMovieDefImpl::FUN_0091D6B0(Callback* callback) {
 NodeList* list = &owner->mid->inner->list;
 Node* node = *(Node* volatile*)list;
 if (node) {
  HashTable hash = { 0 };
  do {
   GLock* lock = &owner->lock;
   lock->Lock();
   if (node->index >= owner->count) { lock->Unlock(); break; }
   void* item = owner->items[node->index];
   lock->Unlock();
   HashEntry* entry = &node->entry;
   StringData** key = &node->entry.value;
   bool found = false;
   if (hash.table) {
    StringData* str = *key;
    HashArgs a = { str->length & 0x7fffffff, str->text };
    unsigned h = Hash(a);
    unsigned bucket = h & hash.table->mask; int index = ((GHash*)&hash)->FUN_00918A20(&key, bucket);
    if (index >= 0 && hash.table && (unsigned)index <= hash.table->mask) found = true;
   }
   if (!found) {
    if (item) callback->visit(this, item, entry->value->text);
    unsigned char value = 1;
    hash.FUN_0091D220(entry, &value);
   }
   node = node->next;
  } while (node);
  hash.FUN_00918EF0();
 }
}


