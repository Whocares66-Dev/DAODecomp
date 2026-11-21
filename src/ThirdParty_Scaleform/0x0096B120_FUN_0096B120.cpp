struct Object;
struct FUN_00980C80_owner { void FUN_00980C80(Object*, bool); };
struct Entry { unsigned key; int unk4; unsigned char type; char pad[3]; FUN_00980C80_owner value; char rest[8]; };
struct Table { unsigned unk0; unsigned last; Entry entries[1]; };
struct Iterator {
 Table** table;
 unsigned index;
 __forceinline Iterator(Table** t, unsigned i) : table(t), index(i) {}
 __forceinline bool IsEnd() const { return !table || !*table || index > (*table)->last; }
 __forceinline void Next() {
  Table* t = *table;
  unsigned last = t->last;
  if (index <= last && ++index <= last) {
   do { if (t->entries[index].key != ~1u) break; ++index; } while(index <= last);
  }
 }
};
struct Container {
 int pad[6]; Table* table;
 __forceinline Iterator Begin() {
  Table* t = table;
  if (!t) return Iterator(0, 0);
  unsigned last = t->last;
  unsigned i = 0;
  Entry* e = t->entries;
  do { if(e->key != ~1u) break; ++i; ++e; } while(i <= last);
  return Iterator(&table, i);
 }
};
// Clears the values of entries whose types require cleanup.
// FUNCTION: 0x0096B120
void __fastcall FUN_0096B120(Container* self) {
 for(Iterator it = self->Begin(); !it.IsEnd(); it.Next()) {
  unsigned char* type = &(*it.table)->entries[it.index].type;
  if (*type == 8 || *type == 11)
   ((FUN_00980C80_owner*)(type + 4))->FUN_00980C80(0, false);
 }
}
