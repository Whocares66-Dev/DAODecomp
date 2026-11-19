// Candidate for 0x0064A8A0 AIMaster::PopEvent. Check: python tools/daocheck.py <this file>

class AIEventList {
public:
    int IsEmpty();
    void* PopFront();
};

class AIMaster {
public:
    void* PopEvent();
    char pad0[0x64];
    AIEventList eventQueue;
};

// FUNCTION: 0x0064A8A0
void* AIMaster::PopEvent() {
    if (eventQueue.IsEmpty() == 1) {
        return 0;
    }
    return eventQueue.PopFront();
}
