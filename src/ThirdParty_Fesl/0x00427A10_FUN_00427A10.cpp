#include <stdio.h>
struct FeslBuf { char pad[0x18]; int unk18; void Reset(); };
struct FeslObject { void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
struct FeslObj { void FUN_004249C0(const char*, const char*, unsigned); };
struct FeslData { char key[32]; const char* content; unsigned size; };
extern const char* DAT_00BF1970;
// Resets a buffer and writes session data entries into it.
// FUNCTION: 0x00427A10
void __stdcall FUN_00427A10(FeslBuf* buf, const char* session, FeslData* data, unsigned count) {
 int storage[8]; char* tmp = (char*)storage;
 const char* txn = DAT_00BF1970;
 buf->Reset();
 buf->unk18 = 0x6773756d;
 ((FeslObject*)buf)->FUN_00424690("TXN", txn);
 if (count > 0) {
  ((FeslObject*)buf)->FUN_00424690("sessionId", session);
  ((FeslObject*)buf)->FUN_00424580("data.[]", count);
  for (unsigned i=0; i<count; ++i) {
   sprintf(tmp, "data.%d.key", i);
   ((FeslObject*)buf)->FUN_00424690(tmp, data[i].key);
   sprintf(tmp, "data.%d.size", i);
   ((FeslObject*)buf)->FUN_00424580(tmp, data[i].size);
   sprintf(tmp, "data.%d.content", i);
   ((FeslObj*)buf)->FUN_004249C0(tmp, data[i].content, data[i].size);
  }
 }
}

