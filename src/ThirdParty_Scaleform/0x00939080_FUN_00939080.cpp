struct NodeValue { int unk0, unk4, cached, unkC; unsigned hash; };
struct Entry { int next; NodeValue* value; int unk8, unkC, unk10; };
struct Table { int count; unsigned mask; int unk8; Entry entries[1]; };
void __fastcall FUN_009808A0(NodeValue*);
struct HashTable {
 Table* table;
 __forceinline void Remove(NodeValue** key, NodeValue* value) {
  NodeValue** temp;
  if (!value->cached) { temp = key; FUN_009808A0(value); }
  else temp = key;
  FUN_00934E40(&temp);
 }
 int FUN_009350E0(NodeValue**, unsigned);
 void* FUN_009386A0(NodeValue**);
 void FUN_00935810(NodeValue**);
 void FUN_00934E40(NodeValue***);
 __forceinline void* Find(NodeValue** key) {
  Table* t = table;
  if (!t) return 0;
  int index = FUN_009350E0(key, (*key)->hash & t->mask);
  if (index < 0) return 0;
  Entry* e = &t->entries[index];
  return e ? &e->value : 0;
 }
};
void __fastcall FUN_009808A0(NodeValue*);
struct Param { int unk0; unsigned char type; };
struct FUN_00939080_T { int pad[0x274/4]; HashTable hash; bool FUN_00939080(Param*, NodeValue**); };
// Removes a key from one of two table representations.
// FUNCTION: 0x00939080
bool FUN_00939080_T::FUN_00939080(Param* p, NodeValue** key) {
 HashTable* h = &hash;
 void* found = p->type > 6 ? h->Find(key) : h->FUN_009386A0(key);
 if (!found) return false;
 if (p->type > 6) { h->FUN_00935810(key); return true; }
 h->Remove(key, *key);
 return true;
}

