#include <windows.h>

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

template <class T>
struct list {
    int pad[4];
    list(int n);
    ~list() throw();
};
}

struct Stub {
    int pad[3];
    Stub();
    void NoOp();
};

void* operator_new(unsigned int size);

class ClientAIMaster {
public:
    std::list<unsigned int> objectIds;
    std::pair<int, bool> walkCursor;
    std::vector<unsigned int> deferredRemovals;
    std::wstring scriptNames;
    std::list<int> delayedEvents;
    Stub* timer;
    unsigned char walking;
    ClientAIMaster();
    ~ClientAIMaster();
};

// FUNCTION: 0x00649B30
ClientAIMaster::ClientAIMaster() : objectIds(-1), deferredRemovals(0), delayedEvents(0)
{
    walking = 0;
    timer = new Stub();
}
