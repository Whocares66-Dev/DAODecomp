struct Interface;
struct Context;
struct InterfaceVTable {
 void* f0; void* f1; void* f2;
 void (__thiscall * volatile f3)(Interface*, void*, Context*);
 void (__thiscall * volatile f4)(Interface*, void*);
};
struct Interface { InterfaceVTable* lpVtbl; };
struct Context { char pad[0x33c0]; Interface* unk33C0; };
struct Manager { char pad[0xf4]; Context* unkF4; };
extern Manager* DAT_00C1D9E4;
struct Owner { char pad[0x2c]; void FUN_00433B10(int, int, int, const char*); };

// Handles a status notification and forwards successful changes to the interface.
// FUNCTION: 0x00434AF0
void __fastcall FUN_00434AF0(char* self, void*, int status, Context* context, int* error)
{
 Manager* manager = DAT_00C1D9E4;
 if (!status) {
  int code = -201;
  if (error) code = *error;
  (*(Owner**)(self-12))->FUN_00433B10(code, 2, 5, "");
 } else if (status == 3 && manager->unkF4 == context) {
  self[4] = 1;
  void* adjusted = self - 16 ? self : 0;
  Interface* iface = manager->unkF4->unk33C0;
  iface->lpVtbl->f4(iface, adjusted);
  Owner* owner = *(Owner**)(self-12);
  void* p = owner ? (char*)owner + 0x2c : 0;
  Context* c = manager->unkF4;
  iface = c->unk33C0;
  iface->lpVtbl->f3(iface, p, c);
 }
}


