#include "DADM/PacketBuffer.h"
#include "ContentManager.h"
#include "EclipseGame.h"

class PRCDownloadingContent { public: char pad0[0xd0]; SmartData::Attribute<int> id; };
class OnlineFeatures { public: char pad0[0x6d20]; ContentManager* contentManager; };

// FUNCTION: 0x004A63D0
void DADM::RemoveContentEntry(int requestId, int kind)
{
 if (kind != 1 && kind != 4 && kind != 6) {
  unsigned i = 0;
  while (i < contentEntries.size()) {
   if ((*contentEntries.GetOrDefault(i))->requestId == requestId) { ((ECBase::ECDynArray<unsigned int>*)&contentEntries)->RemoveAt(i); break; }
   ++i;
  }
  if (EclipseGame::Get()) {
   ContentManager* cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
   if (cm) {
    AttrDownloading* field = &cm->field_0xA4;
    ECBase::ECDynArray<PRCDownloadingContent*>* arr = field->GetValueAddress();
    unsigned j = 0;
    if (((std::vector<unsigned int>*)arr)->size() > 0) {
     do {
      if ((*arr->GetOrDefault(j))->id.Get() == requestId) { ((ECBase::ECDynArray<unsigned int>*)arr)->RemoveAt(j); break; }
      ++j;
     } while (j < ((std::vector<unsigned int>*)arr)->size());
    }
    field->NotifyObservers();
   }
  }
 }
}
