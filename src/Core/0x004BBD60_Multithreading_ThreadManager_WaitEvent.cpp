// Candidate for 0x004BBD60 Multithreading::ThreadManager::WaitEvent. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {

class Event {
public:
    bool Wait(unsigned int timeoutMs);
};

class ThreadManager {
public:
    char pad0[0x60];
    Event event;
    bool WaitEvent();
};

}

// FUNCTION: 0x004BBD60
bool Multithreading::ThreadManager::WaitEvent() {
    return event.Wait(0xffffffff);
}
