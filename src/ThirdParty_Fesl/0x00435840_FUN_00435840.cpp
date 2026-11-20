#pragma pointers_to_members(full_generality, multiple_inheritance)
#include <string.h>
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*,int); void FUN_004244C0(); };
struct FUN_00435840_Class;
typedef void (FUN_00435840_Class::*Callback)();
struct FUN_00433700_Class { void FUN_00433700(FeslFields*, FUN_00435840_Class*, Callback, int, int); };
struct FeslManager;
struct FeslRequest { virtual FUN_00433700_Class* Create(); };
struct FeslService { virtual void f0(); virtual FeslRequest* Request(); char pad[0x68]; void* unk6c; };
struct FeslManager { char pad[0x80]; FeslService* unk80; };
struct FUN_00435840_Class { int unk00; FeslManager* unk04; char pad08[12]; int unk14; char pad18[8]; char unk20[64]; void FUN_00435840(char*); void FUN_00434950(); };
// Creates a request using the supplied string when none is pending.
// FUNCTION: 0x00435840
void FUN_00435840_Class::FUN_00435840(char* text) {
 if (!unk14) {
  char* dest = unk20; if (!text) *dest=0; else strncpy(dest,text,64);
  int buffer[64]; FeslFields fields;
  fields.FUN_00424460((unsigned char*)buffer,256);
  typedef void (__thiscall *Parse)(void*,FeslFields*,char*);
  void* parser=unk04->unk80->unk6c;
  (*(Parse**)parser)[19](parser,&fields,text);
  Callback cb = &FUN_00435840_Class::FUN_00434950; int zero = 0;
  FeslRequest* req = unk04->unk80->Request();
  req->Create()->FUN_00433700(&fields,this,cb,zero,10000);
  unk14=fields.data[9];
  fields.FUN_004244C0();
 }
}


