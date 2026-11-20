struct EntryValue { int unk0, unk4, unk8, refs; unsigned hash; void FUN_009802B0(); };
struct Entry { EntryValue* value; void* other; int unk8; };
struct Table { int unk0; unsigned mask; int unk8; Entry entries[1]; };
int __fastcall FUN_00952020(Table** self, void*, EntryValue*** key, unsigned index);
void __fastcall FUN_00955C70(Table** self, void*, EntryValue*** key, unsigned hash);
typedef int (__thiscall *FindEntry)(Table**, EntryValue***, unsigned);
typedef void (__thiscall *InsertEntry)(Table**, EntryValue***, unsigned);
// Replaces a matching table entry or inserts it when absent.
// FUNCTION: 0x00956380
void __fastcall FUN_00956380(Table** self, void*, EntryValue*** key) {
 EntryValue* value=**key;
 unsigned hash=value->hash;
 Table* t=*self;
 if(t) {
  int index=((FindEntry)FUN_00952020)(self,key,t->mask & hash);
  if(index>=0) {
   ++value->refs;
   Entry* entry=&t->entries[index];
   EntryValue* old=entry->value;
   if(--old->refs==0) old->FUN_009802B0();
   entry->value=value;
   entry->other=**(void***)(key+1);
   return;
  }
 }
 ((InsertEntry)FUN_00955C70)(self,key,hash);
}
