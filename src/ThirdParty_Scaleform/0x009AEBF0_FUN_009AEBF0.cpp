#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct GValue { int type; int pad; double number; };
struct GInterface { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(const char*, GValue*, int); };
struct GTarget { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(void*); };
struct GOwner { virtual void f00(); virtual void f04(); virtual void f08(void*); };
struct GData { int a,b; GOwner* owner; };
struct GRef { int a,b; LONG refs; int data; };
struct GInput { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual GData* f48(); void FUN_0097B3D0(GRef**); };
int** __fastcall FUN_0090F280(int**);
namespace _anon_2DF6E4B4 { class StatusWindowLoader { char pad[0x34]; GTarget* target; GInterface** iface; public: void FUN_009AEBF0(int, GInput*); }; }
// Updates the status window state and notifies the script interface.
// FUNCTION: 0x009AEBF0
void _anon_2DF6E4B4::StatusWindowLoader::FUN_009AEBF0(int unused, GInput* input) {
 if (input) {
  GData* data = input->f48();
  if (data->owner) data->owner->f08(data);
  GRef* ref;
  FUN_0090F280((int**)&ref);
  input->FUN_0097B3D0(&ref);
  target->f54(&ref->data);
  GRef* saved = ref;
  if (InterlockedExchangeAdd(&saved->refs, -1) - 1 == 0) GMemory::Free(saved);
 } else target->f54(0);
 if (*iface) { GValue v; v.type=3; v.number=2.0; (*iface)->f2c("_global.gfx_ime_status_window_state", &v, 1); }
}


