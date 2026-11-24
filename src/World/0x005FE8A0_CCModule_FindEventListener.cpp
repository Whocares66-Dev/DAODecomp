#include "ECBase/ECDynArray.h"
void _invalid_parameter_noinfo();
struct EventListenerEntry { unsigned int eventId; };
class CCModule {
public:
    int pad0[0x184 / 4];
    ECBase::ECDynArray<EventListenerEntry*> eventListeners;
    EventListenerEntry* FindEventListener(unsigned int eventId);
};
// FUNCTION: 0x005FE8A0
EventListenerEntry* CCModule::FindEventListener(unsigned int eventId) {
    for (unsigned int i=0; ; ++i) {
        if (!(i < eventListeners.size())) return 0;
        EventListenerEntry* e=(*eventListeners.GetOrDefault(i));
        if (e && e->eventId == eventId) return e;
    }
}
