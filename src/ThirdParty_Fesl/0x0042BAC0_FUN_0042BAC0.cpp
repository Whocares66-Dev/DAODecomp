#include <stdio.h>
struct FeslConfig {
 void FUN_00424580(const char*, unsigned);
 void FUN_00424690(const char*, const char*);
};
struct FeslOwner { __int64 id; unsigned type; };
struct FeslTxn {
 void FUN_00425F90(FeslConfig*, const char**, unsigned, const char*);
 void FUN_0042BAC0(FeslConfig*, FeslOwner*, const char**, unsigned, const char*);
};
// Writes an optional owner, a list of names, and an optional source.
// FUNCTION: 0x0042BAC0
void FeslTxn::FUN_0042BAC0(FeslConfig* cfg, FeslOwner* owner, const char** values, unsigned count, const char* source) {
 int buf[8];
 if (owner) {
  cfg->FUN_00424580("ownerType", owner->type);
  sprintf((char*)buf, "%I64d", owner->id);
  cfg->FUN_00424690("ownerId", (char*)buf);
 }
 FUN_00425F90(cfg, values, count, "names");
 if (source) {
  cfg->FUN_00424690("sourceType", source);
  sprintf((char*)buf, "%I64d", *(__int64*)(source + 0x20));
  cfg->FUN_00424690("sourceId", (char*)buf);
 }
}
