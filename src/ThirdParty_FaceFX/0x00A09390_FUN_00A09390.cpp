#include <string.h>
bool __cdecl FUN_00A08DE0(unsigned int*, const char*);
struct Entry { unsigned int words[4]; };
struct Bucket { Entry* data; int unk4; unsigned int count; void FUN_00A09160(int); };
struct FxTable { int unk0; int unk4; int unk8; int unkC; Bucket buckets[4096]; bool FUN_00A09390(const char*); };
// Removes a matching string from its hash bucket.
// FUNCTION: 0x00A09390
bool FxTable::FUN_00A09390(const char* text) {
 unsigned int hash = 0x1505;
 unsigned int len = strlen(text);
 for (unsigned int i = 0; i < len; ++i) hash = hash * 33 + text[i];
 Bucket* b = &buckets[hash & 0xfff];
 Entry* p = b->data;
 Entry* end = p + b->count;
 while (p != end) {
  if (FUN_00A08DE0(p->words, text)) { ++unk4; b->FUN_00A09160(p - b->data); return true; }
  ++p;
 }
 return false;
}

