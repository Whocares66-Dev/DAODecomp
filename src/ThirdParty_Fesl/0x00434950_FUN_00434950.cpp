#include <string.h>
struct Stub { unsigned GetDword_0x20(); bool FUN_0041FDE0(const char*, void*, int); __int64 FUN_00424630(const char*, __int64); };
bool __stdcall FUN_0041FDE0(const char*, void*, int);
int FUN_0041E7E0(int,int,int);
typedef void (__thiscall *Callback)(void*, int);
struct Dispatcher { void FUN_00438090(Callback, int); };
void FUN_00431FF0(void*, int);
struct FUN_00431A30 {
 virtual void vf0(); virtual void vf4(int, int);
 char pad04[0x6c]; Dispatcher* unk70; char pad74[8]; char* unk7C;
 void run(const char*, int, __int64);
 __forceinline Dispatcher* GetDispatcher() { if (unk70) return unk70; return (Dispatcher*)((char*)this+0x30); }
};
struct Fn {
 int unk0; FUN_00431A30* target; char pad08[12]; int unk14; char pad18[8]; char unk20[64];
 bool Run(unsigned);
 void FUN_00434950(Stub*, int);
};
// Processes the response and forwards its login data or error.
// FUNCTION: 0x00434950
void Fn::FUN_00434950(Stub* response, int unused) {
 unk14 = 0;
 unsigned error = response->GetDword_0x20();
 if (!error) {
  struct Local { Stub* response; int buf[32]; __int64 id; } local;
  local.response = response;
  response->FUN_0041FDE0("lkey", local.buf, 128);
  local.id = local.response->FUN_00424630("userId", 0);
  char* src = unk20;
  char* dst = target->unk7C + 0x86c;
  if (!src) *dst = 0; else strncpy(dst, src, 64);
  target->run((char*)local.buf, (int)src, local.id);
  target->vf4(14, 0);
 } else if (!Run(response->GetDword_0x20())) {
  FUN_00431A30* t = target;
  if (error == 0xa0 || error == 0xa3) FUN_0041E7E0(0x41434354, 0x45525252, error);
  Dispatcher* p = t->GetDispatcher();
  p->FUN_00438090((Callback)FUN_00431FF0, error);
 }
}



