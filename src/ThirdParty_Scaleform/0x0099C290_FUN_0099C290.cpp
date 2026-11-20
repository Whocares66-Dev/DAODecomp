struct KeyData { int pad[4]; unsigned mask; };
struct KeyInner { KeyData* data; };
struct Key { KeyInner* inner; };
struct Value { char data[2]; void FUN_00983480(Value*); };
struct Entry { int unk0; Value value; char pad[18]; };
struct Table { int unk0; unsigned mask; int unk8; Entry entries[1]; };
struct LookupTable { Table* table; int FUN_0099BA40(Key*, unsigned); bool FUN_0099C290(Key*, Value*); };
__forceinline unsigned maskFor(Key* k, Table* t) { return k->inner->data->mask & t->mask; }
// Looks up a key and copies its value when an output is supplied.
// FUNCTION: 0x0099C290
bool LookupTable::FUN_0099C290(Key* key, Value* dest) {
 if (table) {
  int i = FUN_0099BA40(key, maskFor(key, table));
  if (i >= 0) {
   Entry* entry = &table->entries[i];
   if (entry) {
    if (dest) { Value* value = &entry->value; dest->FUN_00983480(value); dest->data[1] = value->data[1]; }
    return true;
   }
  }
 }
 return false;
}


