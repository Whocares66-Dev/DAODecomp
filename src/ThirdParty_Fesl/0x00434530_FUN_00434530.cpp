#include <string.h>
extern char DAT_00ADFF52[];
struct Stub { char pad[12]; char* text; unsigned GetDword_0x20(); bool FUN_0041FDE0(const char*, void*, int); };
struct FeslInner { char pad[0x92c]; char* unk92C; void* FUN_004326A0(int); };
struct FeslCallbackList {
 int unk0;
 void FUN_00438090(void (*)(), int);
 void FUN_004380E0(void (*)(), int, int, int);
};
struct FeslContext { char pad[0x30]; FeslCallbackList unk30; char pad34[0x3c]; FeslCallbackList* unk70; char pad74[8]; FeslInner* unk7C; char pad80[0x84]; char unk104[32]; __forceinline FeslCallbackList* GetCallbacks() { return unk70 ? unk70 : &unk30; } };
struct FeslHandler { char pad[4]; FeslContext* unk4; char pad8[0x4b4]; int unk4BC; };
void FUN_00432040(); void FUN_00431FE0(); void FUN_00437BA0();
int FUN_0041E7E0(int,int,int);
// Handles a Fesl response and dispatches the corresponding callback.
// FUNCTION: 0x00434530
void __fastcall FUN_00434530(FeslHandler* self, void*, Stub* response, int unused) {
 if (response->GetDword_0x20() == 0) {
  struct { Stub* volatile saved; int data[8]; } buffer; buffer.saved = response; char* version = (char*)buffer.data;
  if (!response->FUN_0041FDE0("version", version, 32)) version[0]=0;
  int len = strlen(buffer.saved->text);
  void* p = self->unk4->unk7C->FUN_004326A0(len);
  if (p) buffer.saved->FUN_0041FDE0("tos",p,len);
  FeslContext* contextCopy = self->unk4;
  char* __restrict destination = contextCopy->unk104;
  strncpy(destination,version,32);
  FeslContext* context = self->unk4;
  FeslInner* __restrict inner = context->unk7C;
  char* s = inner->unk92C;
  if (!s) s = DAT_00ADFF52;
  FeslCallbackList* cb = context->GetCallbacks();
  cb->FUN_00438090(FUN_00432040,(int)s);
 } else switch (self->unk4BC) { case 0: {
  FeslContext* context = self->unk4;
  unsigned code = response->GetDword_0x20();
  if (code == 0xa0 || code == 0xa3) FUN_0041E7E0(0x41434354,0x45525252,code);
  FeslCallbackList* cb = context->GetCallbacks();
  cb->FUN_004380E0(FUN_00437BA0,code,0,0);
 } break; case 1: {
  FeslContext* context = self->unk4;
  unsigned code = response->GetDword_0x20();
  if (code == 0xa0 || code == 0xa3) FUN_0041E7E0(0x41434354,0x45525252,code);
  FeslCallbackList* cb = context->GetCallbacks();
  cb->FUN_00438090(FUN_00431FE0,code);
 } break;
 }
}

