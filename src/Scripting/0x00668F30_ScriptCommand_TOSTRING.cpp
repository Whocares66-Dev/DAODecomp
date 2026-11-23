#pragma strict_gs_check(on)
#include <windows.h>
#include "ScriptStackValue.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
class String { public: void IntToWide(int); void FloatToWide(float); };
class Stub { public: void ZeroDwords_0_4_8(); };
class CVirtualMachine { public: int StackPopValue(ScriptStackValue*); int StackPushString(ECBase::ECString*); };
extern CVirtualMachine* g_pVirtualMachine;
class GameObjectInfo { public: char pad[0xbc]; union { wchar_t data[8]; wchar_t* ptr; }; int size; unsigned capacity; };
class GameObject { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual GameObjectInfo* vf18(); };
class CClientExoApp { public: GameObject* GetGameObjectById(int); };
extern CClientExoApp* g_clientExoApp;
class ScriptCommand { public: int TOSTRING(int,int); };
// FUNCTION: 0x00668F30
int ScriptCommand::TOSTRING(int,int) {
 ECBase::ECString s; ECBase::ECString t; ScriptStackValue v = { (((Stub*)&v)->ZeroDwords_0_4_8(), v.tag), v.value, v.owner };
 if (!g_pVirtualMachine->StackPopValue(&v)) return -639;
 if (v.tag == 3) ((String*)&s)->IntToWide((int)v.value);
 else if (v.tag == 4) ((String*)&s)->FloatToWide(*(float*)&v.value);
 else if (v.tag == 6) {
  GameObject* o = g_clientExoApp->GetGameObjectById((int)v.value);
  if (o) {
   const wchar_t* p;
   if (o->vf18()) { GameObjectInfo* info = o->vf18(); p = info->capacity >= 8 ? info->ptr : info->data; }
   else { ((ECBase::ECString*)&s)->Assign(L"OBJECT_INVALID"); goto push; }
   ((ECBase::ECString*)&s)->Assign(p);
  }
 } else ((ECBase::ECString*)&s)->Assign(L"(can not cast variable to string)");
push:
 if (!g_pVirtualMachine->StackPushString(&s)) return -638;
 return 0;
}



