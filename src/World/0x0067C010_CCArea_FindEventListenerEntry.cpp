#include "ECBase/ECDynArray.h"
void _invalid_parameter_noinfo();
struct EventListenerEntry { unsigned int eventId; };
class CCArea {
public:
    int pad0[0x3B4 / 4];
    ECBase::ECDynArray<EventListenerEntry*> eventListeners;
    EventListenerEntry* FindEventListenerEntry(unsigned int eventId);
};
// FUNCTION: 0x0067C010
EventListenerEntry* CCArea::FindEventListenerEntry(unsigned int eventId) {
    for (unsigned int i=0; ; ++i) {
        if (!(i < eventListeners.size())) return 0;
        EventListenerEntry* e=(*eventListeners.GetOrDefault(i));
        if (e && e->eventId == eventId) return e;
    }
}
