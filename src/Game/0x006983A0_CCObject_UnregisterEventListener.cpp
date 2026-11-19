// Candidate for 0x006983A0 CCObject::UnregisterEventListener.

class Core {
public:
    void VectorRemoveValue(void* const* value);
};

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
        ((Core*)((char*)entry + 4))->VectorRemoveValue(&id);
    }
}
