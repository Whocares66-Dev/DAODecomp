#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
class CVirtualMachine { public: int StackPopObject(unsigned int*); int StackPopString(ECBase::ECString*); int StackPushArray(const ScriptArray* array); };
class CCModule { public: void GetObjectsInAreaByTag(ECBase::ECString*, unsigned int, ECBase::ECDynArray<unsigned int>*); };
class CCAreaOfEffectObject { public: int GetCreaturesInside(ECBase::ECDynArray<unsigned int>*); };
class CClientExoApp { public: CCModule* GetModule(); unsigned int GetAreaById(unsigned int); CCAreaOfEffectObject* GetAreaOfEffectObjectById(unsigned int); };
extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
class ScriptCommand { public: int GetObjectsInAreaOrAOE(int, int); };
// FUNCTION: 0x00672CC0
int ScriptCommand::GetObjectsInAreaOrAOE(int id, int argc) {
 unsigned int objectId;
 if (!g_pVirtualMachine->StackPopObject(&objectId)) return -639;
 ECBase::ECDynArray<unsigned int>* objectVector = 0;
 ECBase::ECDynArray<unsigned int> objects;
 if (id == 0x2c3) {
  ECBase::ECString tag;
  if (argc > 1 && !g_pVirtualMachine->StackPopString(&tag)) return -639;
  unsigned int area = g_clientExoApp->GetAreaById(objectId);
  if (area) {
   if (tag.empty()) objectVector = (ECBase::ECDynArray<unsigned int>*)(area + 0x690);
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

