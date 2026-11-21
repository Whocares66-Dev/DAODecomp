#include <windows.h>
namespace std { class wstring { public: wchar_t pad[14]; wstring(); ~wstring(); }; }
namespace ECBase { class ECString { public: ECString* Assign(const wchar_t*); }; }
class String { public: void IntToWide(int); void FloatToWide(float); };
class Stub { public: void ZeroDwords_0_4_8(); };
class ScriptStackValue { public: int tag; int value; int extra; ScriptStackValue() { ((Stub*)this)->ZeroDwords_0_4_8(); } ~ScriptStackValue(); };
class CVirtualMachine { public: int StackPopValue(ScriptStackValue*); int StackPushString(std::wstring*); };
extern CVirtualMachine* g_pVirtualMachine;
class GameObjectInfo { public: char pad[0xbc]; union { wchar_t data[8]; wchar_t* ptr; }; int size; unsigned capacity; };
class GameObject { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual GameObjectInfo* vf18(); };
class CClientExoApp { public: GameObject* GetGameObjectById(int); };
extern CClientExoApp* g_clientExoApp;
class ScriptCommand { public: int TOSTRING(int,int); };
// FUNCTION: 0x00668F30
int ScriptCommand::TOSTRING(int,int) {
 std::wstring s; std::wstring t; ScriptStackValue v;
 if (!g_pVirtualMachine->StackPopValue(&v)) return -639;
 if (v.tag == 3) ((String*)&s)->IntToWide(v.value);
 else if (v.tag == 4) ((String*)&s)->FloatToWide(*(float*)&v.value);
 else if (v.tag == 6) {
  GameObject* o = g_clientExoApp->GetGameObjectById(v.value);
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



