#include <windows.h>
#include <stdlib.h>
class GMemory { public: static void __stdcall Free(void*); };
class Object { public: const char* data; Object* FUN_0090F2A0(const char*); };
class Key;
class HashTable { public: bool FUN_00919FA0(Key*, int*); };
__forceinline bool Lookup(HashTable* table, const char* s, int* out) { Object key; bool result = table->FUN_00919FA0((Key*)key.FUN_0090F2A0(s), out); const char* obj = key.data; if (InterlockedExchangeAdd((LONG*)(obj + 8), -1) - 1 == 0) GMemory::Free((void*)obj); return result; }
// Parses a numeric index or looks up the supplied string.
// FUNCTION: 0x0091A770
bool FUN_0091A770(HashTable* table, const char* s, int* out, bool numeric) {
 const char* input = s;
 if (!input || !*input) return false;
 if (numeric) {
  bool digit = false;
  const char* p = input;
  do {
   char c = *p;
   if ((unsigned char)(c - '0') <= 9) digit = true;
   else if (((c != '+' && c != '-') || digit) && c != ' ' && c != '\t') break;
   ++p;
   if (!*p) {
    char* end = 0;
    unsigned int v = (unsigned int)strtod(input, &end);
    if (end != input && !*end) { *out = (int)v - 1; return true; }
    return false;
   }
  } while (true);
 }
 return Lookup(table, s, out);
}


