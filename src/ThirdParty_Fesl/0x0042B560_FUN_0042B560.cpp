#include <stdio.h>
class FeslBuf { public: void Reset(); };
class FeslObject : public FeslBuf { public: char pad[0x18]; unsigned unk18; unsigned unk1C; unsigned unk20; void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
extern char* DAT_00BF15A4;
// Builds user information fields in a Fesl object.
// FUNCTION: 0x0042B560
void __stdcall FUN_0042B560(FeslObject* obj, unsigned* ids, unsigned count, const char** names, unsigned nameCount) {
 int valueBuffer[8]; int keyBuffer[64]; char* value = (char*)valueBuffer; char* key = (char*)keyBuffer;
 const char* txn = DAT_00BF15A4;
 obj->Reset(); obj->unk18 = 0x61636374; obj->FUN_00424690("TXN", txn);
 if (count > 0) {
  if (nameCount > 0) { obj->unk20 = 0x15; return; }
  obj->FUN_00424580("userInfo.[]",count);
  
  for (unsigned i=0; i<count; ++i) {
   sprintf(key,"userInfo.%i.userId",i);
   sprintf(value,"%I64d",*(__int64*)(ids+i*4+2));
   obj->FUN_00424690(key,value);
   sprintf(key,"userInfo.%i.namespace",i);
   obj->FUN_00424690(key,(const char*)ids[i*4]);
  }
 }
 if (nameCount > 0) {
  if (count > 0) { obj->unk20 = 0x15; return; }
  obj->FUN_00424580("userInfo.[]",nameCount);
  for (unsigned i=0; i<nameCount; ++i) {
   sprintf(key,"userInfo.%i.userName",i);
   obj->FUN_00424690(key,names[i*2+1]);
   sprintf(key,"userInfo.%i.namespace",i);
   obj->FUN_00424690(key,names[i*2]);
  }
 }
}



