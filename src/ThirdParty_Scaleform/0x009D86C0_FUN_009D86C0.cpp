struct Entry { int next, hash; void* object; int unkC, unk10; };
struct Table { int a,b; Entry entries[1]; };
struct S { Table* table; char FUN_009D76C0(int,int,int); int FUN_009D86C0(int*,int); };
// Searches a chain for a matching key.
// FUNCTION: 0x009D86C0
int S::FUN_009D86C0(int* key, int index) {
 Entry* e = &table->entries[index];
 int i = index;
 if (e->next != -2 && e->hash == index) {
  do {
   if (e->hash == index && ((S*)e->object)->FUN_009D76C0(e->unk10,key[0],key[2])) return i;
   i = e->next;
   if (i == -1) break;
   e = &table->entries[i];
  } while (true);
 }
 return -1;
}
