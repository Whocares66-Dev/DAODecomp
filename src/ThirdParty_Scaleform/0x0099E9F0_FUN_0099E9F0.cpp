struct ScaleformKey;
struct HashOp { unsigned FUN_0099E000(ScaleformKey*); };
struct KeySlot { ScaleformKey* key; bool FUN_0099DEE0(ScaleformKey**); };
struct Entry { unsigned next, hash; KeySlot value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct ScaleformHash { Table* table; void FUN_0099E9F0(ScaleformKey**); };
// Removes the matching key from the hash table.
// FUNCTION: 0x0099E9F0
void ScaleformHash::FUN_0099E9F0(ScaleformKey** key) {
 if (!table) return;
 
 unsigned code = ((HashOp*)&key)->FUN_0099E000(*key);
 unsigned current = table->mask;
 current &= code;
 Entry* entry = &table->entries[current];
 if (entry->next == 0xfffffffe || entry->hash != current) return;
 unsigned hash = current; unsigned prev = 0xffffffff;
 for (;;) {
  if (entry->hash == hash) {
   ScaleformKey* value = *key;
   if (entry->value.FUN_0099DEE0(&value)) {
    if (hash == current) {
     unsigned next = entry->next;
     if (next != 0xffffffff) {
      Entry* other = &table->entries[next];
      entry->next = 0xfffffffe;
      *entry = *other;
      entry = other;
     }
    } else table->entries[prev].next = entry->next;
    entry->next = 0xfffffffe;
    --table->count;
    return;
   }
  }
  prev = current;
  current = entry->next;
  if (current == 0xffffffff) break;
  entry = &table->entries[current];
 }
}

