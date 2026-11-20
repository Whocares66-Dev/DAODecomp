#include <string.h>
#include <stdio.h>
class FeslBuf {
public:
 char pad0[0x18];
 int unk18;
 char pad1c[0xc];
 int unk28;
 void Reset();
 void FUN_00424580(const char*, int);
 void FUN_00424690(const char*, const char*);
};
struct FeslPair { const char* name; const char* value; };
// Initializes a Fesl buffer and adds named parameters.
// FUNCTION: 0x004292A0
void __stdcall FUN_004292A0(FeslBuf* buf, int lid, int gid, int pid, FeslPair* pairs, int count) {
 buf->Reset();
 buf->unk18 = 0x50454e54;
 buf->unk28 = 3;
 buf->FUN_00424580("LID", lid);
 buf->FUN_00424580("GID", gid);
 buf->FUN_00424580("PID", pid);
 for (int i = 0; i < count; ++i) {
  struct { int words[16]; } storage;
  char* name = (char*)&storage;
  name[0] = 0;
  memset(name + 1, 0, 63);
  sprintf(name, "P-%s", pairs[i].name);
  buf->FUN_00424690(name, pairs[i].value);
 }
}

