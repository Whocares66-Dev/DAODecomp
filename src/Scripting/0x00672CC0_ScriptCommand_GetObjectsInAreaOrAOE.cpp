#include <windows.h>
namespace std {
class wstring { public: wchar_t buf[8]; unsigned int unk10; unsigned int size; unsigned int capacity; wstring(); ~wstring(); };
template<class T> class vector { public: void* a; void* b; void* c; void* d; vector(unsigned int); void _Tidy() throw(); ~vector() { _Tidy(); } };
}
class ScriptArray { public: int tag; void* ref; ScriptArray(std::vector<void*>*); ~ScriptArray(); };
class CVirtualMachine { public: int StackPopObject(unsigned int*); int StackPopString(std::wstring*); int StackPushArray(ScriptArray*); };
class CCModule { public: void GetObjectsInAreaByTag(std::wstring*, unsigned int, std::vector<void*>*); };
class CCAreaOfEffectObject { public: int GetCreaturesInside(std::vector<void*>*); };
class CClientExoApp { public: CCModule* GetModule(); unsigned int GetAreaById(unsigned int); CCAreaOfEffectObject* GetAreaOfEffectObjectById(unsigned int); };
extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
class ScriptCommand { public: int GetObjectsInAreaOrAOE(int, int); };
// FUNCTION: 0x00672CC0
int ScriptCommand::GetObjectsInAreaOrAOE(int id, int argc) {
 unsigned int objectId;
 if (!g_pVirtualMachine->StackPopObject(&objectId)) return -639;
 std::vector<void*>* objectVector = 0;
 std::vector<void*> objects(0);
 if (id == 0x2c3) {
  std::wstring tag;
  if (argc > 1 && !g_pVirtualMachine->StackPopString(&tag)) return -639;
  unsigned int area = g_clientExoApp->GetAreaById(objectId);
  if (area) {
   if (!tag.size) objectVector = (std::vector<void*>*)(area + 0x690);
   else g_clientExoApp->GetModule()->GetObjectsInAreaByTag(&tag, area, &objects);
  }
 } else {
  CCAreaOfEffectObject* aoe = g_clientExoApp->GetAreaOfEffectObjectById(objectId);
  if (aoe) aoe->GetCreaturesInside(&objects);
 }
 if (!objectVector) objectVector = &objects;
 ScriptArray* param = new ScriptArray(objectVector);
 if (!g_pVirtualMachine->StackPushArray(param)) return -638;
 delete param;
 return 0;
}


