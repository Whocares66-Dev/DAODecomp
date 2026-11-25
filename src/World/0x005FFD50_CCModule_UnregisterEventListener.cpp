class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};

#include "CCModule.h"


// FUNCTION: 0x005FFD50
void CCModule::UnregisterEventListener(void* listener, int eventId)
{
    void* pvVar1 = FindEventListener(eventId);
    if (pvVar1 != 0) {
        eventId = (int)listener;
        ((Core*)((char*)pvVar1 + 4))->VectorRemoveValue<void*>((void*)&eventId);
    }
}
