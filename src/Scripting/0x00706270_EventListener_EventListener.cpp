// Candidate for 0x00706270 EventListener::EventListener. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template <class T>
struct vector {
    vector(unsigned int count);
};
}

class EventListener {
public:
    EventListener();
    int unk0;
    std::vector<int> unk4;
};

// FUNCTION: 0x00706270
EventListener::EventListener()
    : unk4(0)
{
    unk0 = 0;
}
