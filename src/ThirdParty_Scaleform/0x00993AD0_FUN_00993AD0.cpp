class GMemory { public: static void __stdcall Free(void*); };
void __fastcall FUN_00924950(void*);
struct Record { int key; int unk4; void* value; };
struct Table { int unk0; int count; Record records[1]; };
__forceinline void clear(Table** owner, unsigned count) {
 for (unsigned i=0; i <= count; ++i) {
  Record* record = &(*owner)->records[i];
  if (record->key != -2) {
   if (record->value) FUN_00924950(record->value);
   record->key = -2;
  }
 }
 GMemory::Free(*owner);
 *owner = 0;
}
// Releases live records and their table.
// FUNCTION: 0x00993AD0
void __fastcall FUN_00993AD0(Table** owner) {
 if (*owner) clear(owner, (*owner)->count);
}

