#include <stdio.h>
class FeslObject { public: void FUN_00424580(unsigned, unsigned); void FUN_00424690(const char*, const char*); };
class FeslContext;
void FUN_004277E0(FeslContext*, const char*, unsigned);
struct Entry { unsigned ut, pt; const char* k; float v; const char* t; };
// Serializes a list of entries with indexed keys.
// FUNCTION: 0x0042C2E0
void FUN_0042C2E0(FeslObject* object, const char* prefix, Entry* entries, unsigned count) {
 struct Buffer { int words[16]; } keybuf, valuebuf;
 char* key = (char*)&keybuf; char* value = (char*)&valuebuf;
 sprintf(key, "%ss.[]", prefix);
 object->FUN_00424580((unsigned)key, count);
 for (unsigned i=0; i<count; ++i) {
  sprintf(key, "%ss.%d.ut", prefix, i);
  object->FUN_00424580((unsigned)key, entries[i].ut);
  sprintf(key, "%ss.%d.k", prefix, i);
  object->FUN_00424690(key, entries[i].k);
  sprintf(key, "%ss.%d.v", prefix, i);
  sprintf(value, "%.4f", (double)entries[i].v);
  object->FUN_00424690(key, value);
  sprintf(key, "%ss.%d.t", prefix, i);
  object->FUN_00424690(key, entries[i].t);
  sprintf(key, "%ss.%d.pt", prefix, i);
  FUN_004277E0((FeslContext*)object, key, entries[i].pt);
 }
}

