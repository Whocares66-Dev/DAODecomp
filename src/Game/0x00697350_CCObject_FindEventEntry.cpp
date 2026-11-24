#include "ECBase/ECDynArray.h"
namespace std {
}
struct EventListenerEntry { int eventType; };
class CCObject { public: int pad0[0xA6]; ECBase::ECDynArray<EventListenerEntry*> eventListeners; EventListenerEntry* FindEventEntry(int eventType); };
// FUNCTION: 0x00697350
EventListenerEntry* CCObject::FindEventEntry(int eventType) {
 for(unsigned i=0; i<eventListeners.size(); ++i) {
  EventListenerEntry* e = eventListeners[i];
  if(e && e->eventType == eventType) return e;
 }
 return 0;
}
