// Candidate for 0x006499D0 ClientAIMaster::IsFrontEventDue.

namespace std {
template<class T> class list {
public:
    int unk0;
    int unk4;
    int size;
    T& front();
};
}

namespace EC {
class WorldTimer {
public:
    int CompareTimes(int day1, int ms1, int day2, int ms2);
};
}

class CClientExoApp {
public:
    char pad0[0xd4];
    EC::WorldTimer* worldTimer;
};

extern CClientExoApp* g_clientExoApp;

struct DelayedEvent {
    int unk0;
    int a;
    int b;
};

class ClientAIMaster {
public:
    char pad0[0x48];
    std::list<unsigned int> delayedEvents;
    int IsFrontEventDue(int day, int time);
};

// FUNCTION: 0x006499D0
int ClientAIMaster::IsFrontEventDue(int day, int time)
{
    if (delayedEvents.size == 0)
        return 0;
    unsigned int& v = delayedEvents.front();
    DelayedEvent* e = (DelayedEvent*)v;
    int b = e->b;
    int a = e->a;
    EC::WorldTimer* w = g_clientExoApp->worldTimer;
    int r = w->CompareTimes(a, b, day, time);
    return r <= 0;
}
