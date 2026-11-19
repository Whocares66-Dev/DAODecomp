struct Core {
    void VectorRemoveValue(void* value);
};

class CCArea {
public:
    void* FindEventListenerEntry(int eventId);
    void UnregisterEventListener(unsigned int listener_id, int event_id);
};

// FUNCTION: 0x0067FAF0
void CCArea::UnregisterEventListener(unsigned int listener_id, int event_id)
{
    void* pvVar1 = FindEventListenerEntry(event_id);
    if (pvVar1 != 0) {
        event_id = listener_id;
        ((Core*)((char*)pvVar1 + 4))->VectorRemoveValue(&event_id);
    }
}
