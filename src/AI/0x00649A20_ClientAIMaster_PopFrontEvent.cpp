// Candidate for 0x00649A20 ClientAIMaster::PopFrontEvent.

namespace Core {
struct ListQueue {
    int unk0;
    int unk4;
    int size;
    unsigned int PopFront();
};
}

class ClientAIMaster {
public:
    char pad0[0x48];
    Core::ListQueue delayedEvents;
    void* PopFrontEvent();
};

// FUNCTION: 0x00649A20
void* ClientAIMaster::PopFrontEvent()
{
    if (delayedEvents.size == 0)
        return 0;
    return (void*)delayedEvents.PopFront();
}
