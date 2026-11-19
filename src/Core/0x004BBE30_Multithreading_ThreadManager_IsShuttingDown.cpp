// Candidate for 0x004BBE30 Multithreading::ThreadManager::IsShuttingDown. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {

class Event {
public:
    bool Wait(int timeout);
};

class ThreadManager {
public:
    char pad0[0x60];
    Event event;
    bool IsShuttingDown();
};

}

// FUNCTION: 0x004BBE30
bool Multithreading::ThreadManager::IsShuttingDown() {
    return event.Wait(0);
}
