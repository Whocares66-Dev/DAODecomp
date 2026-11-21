#include <string.h>
struct EntryValue { char* data; int unk4; EntryValue* next; int unkC; volatile unsigned hash; unsigned length; };
struct Entry { int next; EntryValue* value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct CompareData { char* data; unsigned hash, length; };
unsigned FUN_0097FCD0(int, int);
struct FUN_00980540_Class {
 Table* table; EntryValue* freeHead; char pad8[12]; EntryValue sentinel;
 char* FUN_0097FE10(unsigned);
 void FUN_0097FE50(void*, unsigned);
 __declspec(noalias) int FUN_0097FED0(const CompareData*, unsigned);
 void FUN_0097FD70();
 void FUN_00980080(EntryValue* const&, unsigned);
 EntryValue* FUN_00980540(const char*, unsigned, const char*, unsigned);
};
// Concatenates two byte sequences and interns the resulting string.
// FUNCTION: 0x00980540
EntryValue* FUN_00980540_Class::FUN_00980540(const char* a, unsigned n, const char* b, unsigned m) {
 unsigned len = n + m;
 char* data = FUN_0097FE10(len);
 if (data) {
  if (n > 0) memcpy(data, a, n);
  if (m > 0) memcpy(data+n, b, m);
  data[len] = 0;
  CompareData key;
  key.data = data;
  key.hash = FUN_0097FCD0((int)data, len);
  key.length = len;
  if (table) {
   unsigned bucket = key.hash & table->mask;
   int index = FUN_0097FED0(&key, bucket);
   if (index >= 0) {
    EntryValue* result = table->entries[index].value;
    FUN_0097FE50(data, len);
    return result;
   }
  }
  if (!freeHead) FUN_0097FD70();
  EntryValue* result = freeHead;
  if (result) freeHead = result->next;
  m = (unsigned)result;
  if (m) {
   result->unkC = 0;
   result->length = len;
   result->data = data;
   result->hash = key.hash;
   result->next = 0;
   FUN_00980080((EntryValue* const&)m, result->hash);
   return result;
  }
  FUN_0097FE50(data, len);
 }
 return &sentinel;
}


