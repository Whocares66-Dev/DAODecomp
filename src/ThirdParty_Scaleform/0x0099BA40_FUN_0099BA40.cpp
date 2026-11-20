struct Item {
    const char* unk0;
    void* unk4;
    Item* unk8;
    int unkC;
    unsigned unk10;
};
void __fastcall FUN_009808A0(Item*);
struct Entry { int next; Item* item; int pad[4]; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };
struct Key { Item* p; };
struct Wrap { const Key& query; };
struct Hash { Table* table; unsigned FUN_0099BA40(Wrap* key, unsigned index); };
__forceinline bool matches(const Key& k, Item* const& item) {
    if (!item->unk8) FUN_009808A0(item);
    return k.p->unk8 == item->unk8;
}
// Finds an entry in a chained hash table by its key.
// FUNCTION: 0x0099BA40
unsigned Hash::FUN_0099BA40(Wrap* key, unsigned index) {
 Table* t = table;
 Entry* e = &t->entries[index];
 unsigned cur = index;
 if (e->next == -2 || (e->item->unk10 & t->mask) != index) return -1;
 do {
   if ((e->item->unk10 & t->mask) == index) {
     if (matches(key->query, e->item)) return cur;
   }
   cur = e->next;
   if (cur == -1) return -1;
   t = table;
   e = &t->entries[cur];
 } while (true);
}
