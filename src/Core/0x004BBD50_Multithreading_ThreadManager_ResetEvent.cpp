// Candidate for 0x004BBD50 Multithreading::ThreadManager::ResetEvent. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {

class Event {
public:
    bool Reset();
};

class ThreadManager {
public:
    char pad0[0x60];
    Event event;
    bool ResetEvent();
};

}

// FUNCTION: 0x004BBD50
bool Multithreading::ThreadManager::ResetEvent() {
    return event.Reset();
}
