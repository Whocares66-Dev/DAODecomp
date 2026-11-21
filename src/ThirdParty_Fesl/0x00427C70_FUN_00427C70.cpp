#include <stdio.h>
struct FeslObject {
 void FUN_00424580(const char*, unsigned);
 void FUN_00424690(const char*, const char*);
};
struct Pair { const char* key; const char* value; };
// Writes two arrays of key-value pairs into a Fesl object.
// FUNCTION: 0x00427C70
void __stdcall FUN_00427C70(FeslObject* obj, const char* name, Pair* a, unsigned na, Pair* b, unsigned nb) {
 int storage[32];
 char* buf = (char*)storage;
 const char* n = name;
 unsigned count = nb;
 FeslObject* o = obj;
 sprintf(buf, "%s.[]", n);
 o->FUN_00424580(buf, na + count);
 unsigned i;
 for (i=0; i<count; ++i) {
  sprintf(buf, "%s.%d.key", n, i);
  o->FUN_00424690(buf, b[i].key);
  sprintf(buf, "%s.%d.value", n, i);
  o->FUN_00424690(buf, b[i].value);
 }
 for (i=0; i<na; ++i, ++count) {
  sprintf(buf, "%s.%d.key", n, count);
  o->FUN_00424690(buf, a[i].key);
  sprintf(buf, "%s.%d.value", n, count);
  o->FUN_00424690(buf, a[i].value);
 }
}


