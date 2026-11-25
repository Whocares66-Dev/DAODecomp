#include "ECBase/ECDynArray.h"
#include "ContentManager.h"
#include "EclipseGame.h"
#include "ECBase/ECString.h"
#include <vector>
namespace ECBase {
class AddInRecord { public: int pad0[7]; ECBase::ECString name; char pad1[0x15e-0x38]; bool unk15e; char pad2; bool unk160; char pad3[0x2a4-0x161]; };
}
class OnlineFeatures { public: char pad0[0x6d20]; ContentManager* contentManager; };
class AddInsManager : public ECBase::ECDynArray<ECBase::AddInRecord> { public: void MarkAddInSeen(ECBase::ECString* uid, bool quiet); };
// FUNCTION: 0x005F10B0
void AddInsManager::MarkAddInSeen(ECBase::ECString* uid, bool quiet) {
 if (!quiet) {
  quiet=false;
  unsigned i=0;
  if(GetCount()>0) {
   do {
    if ((*this)[i].name.ToLowerAscii() == uid->ToLowerAscii()) {
     quiet |= !(*this)[i].unk160;
     (*this)[i].unk160=true;
     (*this)[i].unk15e=true;
    }
    ++i;
   } while(i<GetCount());
   if(quiet) { EclipseGame* game=EclipseGame::Get(); if(game) { OnlineFeatures* of=game->GetOnlineFeatures(); if(of->contentManager) of->contentManager->Refresh(0,0); } }
  }
 }
}


