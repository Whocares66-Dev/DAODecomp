#include <stdio.h>
struct FeslObject { int pad0[6]; unsigned tag; void FUN_00424690(const char*, const char*); void FUN_00424580(unsigned, unsigned); };
struct FeslBuf : FeslObject { void Reset(); };
void FUN_0042C2E0(FeslObject*, const char*, unsigned, unsigned);
extern const char* DAT_00BF1AA8;
extern const char DAT_00AE4698[];
// Serializes a rank transaction and its user records into the FESL buffer.
// FUNCTION: 0x0042CD40
void __stdcall FUN_0042CD40(FeslBuf* obj, unsigned* records, unsigned count) {
 int id[8], key[16], prefix[16];
 const char* value = DAT_00BF1AA8;
 obj->Reset();
 obj->tag = 0x72616e6b;
 obj->FUN_00424690("TXN", value);
 unsigned i = 0;
 if (count > 0) {
  unsigned* p = records + 5;
  do {
   struct { __int64 owner, type; } entry; entry.owner = *(__int64*)(p-5); entry.type = *(__int64*)(p-3);
   if (entry.owner) {
    sprintf((char*)key, "u.%d.o", i);
    sprintf((char*)id, "%I64d", entry.owner);
    obj->FUN_00424690((char*)key, (char*)id);
    sprintf((char*)key, "u.%d.ot", i);
    obj->FUN_00424580((unsigned)key, (unsigned)entry.type);
   }
   sprintf((char*)prefix, "u.%d.", i);
   FUN_0042C2E0(obj, (char*)prefix, *p, p[-1]);
   ++i;
   p += 6;
  } while (i < count);
 }
 obj->FUN_00424580((unsigned)DAT_00AE4698, count);
}




