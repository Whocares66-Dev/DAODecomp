#include <stdio.h>
extern const char* DAT_00BF15A4;
class FeslBuf { public: void Reset(); };
class FeslObject : public FeslBuf {
public:
 char pad[0x18]; unsigned unk18; char pad1C[4]; unsigned unk20;
 void FUN_00424580(const char*, unsigned);
 void FUN_00424690(const char*, const char*);
};
// Builds a userInfo list using one of three identifier forms.
// FUNCTION: 0x0042B390
void __stdcall FUN_0042B390(FeslObject* obj, __int64* ids, unsigned nids, const char** names, unsigned nnames, __int64* xuids, unsigned nxuids)
{
 struct Buffer32 { int data[8]; } value; struct Buffer256 { int data[64]; } key;
 const char* txn = DAT_00BF15A4;
 obj->Reset(); obj->unk18 = 0x61636374; obj->FUN_00424690("TXN", txn);
 if (nids > 0) {
  if (nnames > 0 || nxuids > 0) goto error;
  obj->FUN_00424580("userInfo.[]", nids);
  for (unsigned i=0; i<nids; ++i) {
   sprintf((char*)&key, "userInfo.%i.userId", i);
   sprintf((char*)&value, "%I64d", ids[i]);
   obj->FUN_00424690((char*)&key, (char*)&value);
  }
 }
 if (nnames > 0) {
  if (nids > 0 || nxuids > 0) goto error;
  obj->FUN_00424580("userInfo.[]", nnames);
  for (unsigned i=0; i<nnames; ++i) {
   sprintf((char*)&key, "userInfo.%i.userName", i);
   obj->FUN_00424690((char*)&key, names[i]);
  }
 }
 if (nxuids > 0) {
  if (nnames > 0 || nids > 0) goto error;
  obj->FUN_00424580("userInfo.[]", nxuids);
  for (unsigned i=0; i<nxuids; ++i) {
   sprintf((char*)&key, "userInfo.%i.xuid", i);
   sprintf((char*)&value, "%I64d", xuids[i]);
   obj->FUN_00424690((char*)&key, (char*)&value);
  }
 }
 return;
error:
 obj->unk20 = 0x15;
}
