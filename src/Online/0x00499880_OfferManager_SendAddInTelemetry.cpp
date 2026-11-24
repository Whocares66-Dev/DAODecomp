#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Isolate the legacy string helpers from the verified ECString declarations.
#define std AddInStringTypes
#define ECBase AddInStringBase
#include "Legacy/AddInItemStandIns.h"  // verified class header (tools/adopt.py)
#undef ECBase
#undef std
namespace ECBase {

}
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; volatile int first; int last; int unkC;
 static T s_default;
 unsigned GetCount();
 __forceinline unsigned Size() const { int start=first; return start ? (last-start)/(int)sizeof(T) : 0; }
 __forceinline T& operator[](unsigned i) { if(i < Size()) return ((T*)first)[i]; return s_default; }
};
}
class ContentManager { public: void Refresh(char, char); };
class OnlineFeatures { public: int pad[0x6d20/4]; ContentManager* contentManager; void SendOnlineTelemetry(unsigned, unsigned, ECBase::ECString*, int); };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
class OfferManager {
public:
 ECBase::ECDynArray<AddInItem> addIns0, addIns;
 int pad20[0x70/4]; unsigned char unk90, unk91;
 void SendAddInTelemetry();
};
// FUNCTION: 0x00499880
void OfferManager::SendAddInTelemetry() {
 bool changed = false;
 unsigned i=0;
 if(addIns0.GetCount()>0) {
  do {
   bool missing=true;
   for(unsigned j=0; j<addIns.Size(); ++j) {
    if(((ECBase::ECString&)addIns0[i].w38) == ((ECBase::ECString&)addIns[j].w38)) { missing=false; break; }
   }
   changed |= missing;
   if(missing && EclipseGame::Get()) {
    ECBase::ECString* name=(ECBase::ECString*)&addIns0[i].w38;
    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45,0x504f4152,name,0);
   }
   ++i;
  } while(i<addIns0.GetCount());
  if(changed && EclipseGame::Get()) {
   unk91=1;
   OnlineFeatures* online=EclipseGame::Get()->GetOnlineFeatures();
   if(online->contentManager) online->contentManager->Refresh(1,1);
  }
 }
}
