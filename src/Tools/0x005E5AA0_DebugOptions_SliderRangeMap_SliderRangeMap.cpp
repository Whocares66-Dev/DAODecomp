namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
}

namespace DebugOptions {
struct SliderIter {
    void* owner;
    void* node;
};

struct Range {
    float a;
    float b;
};

class MapBase {
public:
    ~MapBase();
    SliderIter FUN_005E5880(SliderIter first, SliderIter last);
    SliderIter begin();
    SliderIter end();
private:
    int unk0;
    void* head;
    int size;
};

class SliderRangeMap : public MapBase {
public:
    ~SliderRangeMap();
private:
    std::wstring name;
    Range range;
};

inline SliderIter MapBase::begin()
{
    SliderIter r;
    r.owner = this;
    r.node = *(void**)head;
    return r;
}

inline SliderIter MapBase::end()
{
    SliderIter r;
    r.owner = this;
    r.node = head;
    return r;
}

inline MapBase::~MapBase()
{
    FUN_005E5880(begin(), end());
    operator delete(head);
    head = 0;
    size = 0;
}
}

// FUNCTION: 0x005E5AA0
DebugOptions::SliderRangeMap::~SliderRangeMap()
{
}
