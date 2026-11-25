#include "CCObject.h"

class EventListenerEntry { public: int eventType; };

// FUNCTION: 0x00697350
EventListenerEntry* CCObject::FindEventEntry(int eventType)
{
    for (unsigned i = 0; i < eventListeners.size(); ++i) {
        EventListenerEntry* e = eventListeners[i];
        if (e && e->eventType == eventType) return e;
    }
    return 0;
}
