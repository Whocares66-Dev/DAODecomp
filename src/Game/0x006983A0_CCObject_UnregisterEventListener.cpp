#include "ECBase/ECDynArray.h"
// Candidate for 0x006983A0 CCObject::UnregisterEventListener.


class CCObject {
public:
    void* FindEventEntry(int eventType);
    void UnregisterEventListener(unsigned int listenerId, int eventType);
};

// FUNCTION: 0x006983A0
void CCObject::UnregisterEventListener(unsigned int listenerId, int eventType)
{
    void* entry = FindEventEntry(eventType);
    if (entry != 0) {
        void* id = (void*)listenerId;
        ((ECBase::ECDynArray<void*>*)((char*)entry + 4))->RemoveValue(id);
    }
}
