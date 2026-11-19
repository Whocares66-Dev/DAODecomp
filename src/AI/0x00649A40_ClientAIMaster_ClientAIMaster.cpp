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
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};

template <class T>
struct list {
    int pad[4];
    ~list();
};
}

namespace Core {
struct ListQueue {
    int unk0;
    int unk4;
    int size;
    char buf[4];
    ~ListQueue() throw();
};
}

struct Stub {
    void NoOp();
};

void operator_delete(void* p);

class ClientAIMaster {
public:
    Core::ListQueue objectIds;
    char pad0[0x1c - 0x10];
    std::vector<unsigned int> deferredRemovals;
    std::wstring scriptNames;
    Core::ListQueue delayedEvents;
    Stub* timer;
    unsigned char walking;
    ~ClientAIMaster();
};

// FUNCTION: 0x00649A40
ClientAIMaster::~ClientAIMaster()
{
    Stub* t = timer;
    if (t) {
        t->NoOp();
        operator_delete(t);
        timer = 0;
    }
}
