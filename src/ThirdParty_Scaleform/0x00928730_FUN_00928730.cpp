struct StringData { unsigned length; int unk4; int unk8; unsigned char text[1]; };
struct RCPtr { StringData* data; void Assign(const RCPtr&); };
struct RefObject;
struct RefOps { void (__thiscall *add)(RefObject*); void (__fastcall *release)(RefObject*, int); };
struct RefObject { int unk0, unk4; RefOps* ops; };
struct Pair { RCPtr* key; RefObject** value; };
struct Entry { RCPtr key; RefObject* value; int unk8; };
struct Table { int unk0; unsigned mask; int unk8; Entry entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
__forceinline unsigned Hash(const unsigned char* text, unsigned length) { return FUN_0090F100(text, length & 0x7fffffff, 0x1505); }
struct HashTable {
 Table* table;
 int FUN_00924690(Pair*, unsigned);
 void FUN_00928310(Pair*, unsigned);
 void FUN_00928730(Pair*);
};
// Updates an existing entry or inserts the supplied pair.
// FUNCTION: 0x00928730
void HashTable::FUN_00928730(Pair* pair) {
 unsigned hash = Hash(pair->key->data->text, pair->key->data->length);
 if (table) {
  unsigned bucket = table->mask; bucket &= hash; int index = FUN_00924690(pair, bucket);
  if (index >= 0) {
   Entry* entry = &table->entries[index];
   entry->key.Assign(*pair->key);
   RefObject** value = pair->value;
   if (*value) (*value)->ops->add(*value);
   if (entry->value) entry->value->ops->release(entry->value, 0);
   entry->value = *value;
   return;
  }
 }
 FUN_00928310(pair, hash);
}

