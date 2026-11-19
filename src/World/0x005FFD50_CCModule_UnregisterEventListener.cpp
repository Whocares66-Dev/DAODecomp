class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};

class CCModule {
public:
    void* FindEventListener(unsigned int id);
    void UnregisterEventListener(void* listener, int eventId);
};

// FUNCTION: 0x005FFD50
void CCModule::UnregisterEventListener(void* listener, int eventId)
{
    void* pvVar1 = FindEventListener(eventId);
    if (pvVar1 != 0) {
        eventId = (int)listener;
        ((Core*)((char*)pvVar1 + 4))->VectorRemoveValue<void*>((void*)&eventId);
    }
}
