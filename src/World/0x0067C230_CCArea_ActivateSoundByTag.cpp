#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "CCArea.h"
void __cdecl _invalid_parameter_noinfo();
class CCSoundObject { public: int pad0[0xb8/4]; ECBase::ECString tag; void SetActive(bool); };
class CClientExoApp { public: CCSoundObject* GetSoundObjectById(unsigned); };
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0067C230
unsigned char CCArea::ActivateSoundByTag(const ECBase::ECString& tag, bool active) {
 bool found=false;
 unsigned count=objectIds.size();
 for(unsigned i=0; i<count; ++i) {
  CCSoundObject* obj=g_clientExoApp->GetSoundObjectById(objectIds[i]);
  if(obj && obj->tag==tag) { obj->SetActive(active); found=true; }
 }
 return found;
}
