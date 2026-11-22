#include <windows.h>
#include "ObjectTimer.h"  // verified class header (tools/adopt.py)

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};

template <class T>
struct vector {
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};

template <class K, class V>
struct pair {
    void* cursor[3];
    pair();
};


}

namespace Core {
template<class T> struct ListQueue {
    int pad[4];
    ListQueue(int n);
    ~ListQueue() throw();
};
}

// Construction is provided out of line by the engine.
struct ConstructedObjectTimer : ObjectTimer {
    ConstructedObjectTimer();
};

void* operator_new(unsigned int size);

class ClientAIMaster {
public:
    Core::ListQueue<unsigned int> objectIds;
    std::pair<int, bool> walkCursor;
    std::vector<unsigned int> deferredRemovals;
    std::wstring scriptNames;
    Core::ListQueue<int> delayedEvents;
    ObjectTimer* timer;
    unsigned char walking;
    ClientAIMaster();
    ~ClientAIMaster();
};

// FUNCTION: 0x00649B30
ClientAIMaster::ClientAIMaster() : objectIds(-1), deferredRemovals(0), delayedEvents(0)
{
    walking = 0;
    timer = new ConstructedObjectTimer();
}

