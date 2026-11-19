// Candidate for 0x006F6210 PlotDestinationMap::PlotDestinationMap.

namespace ECBase {
struct ECString {
    int pad[1];
};
template <class T>
struct ECDynArray {
    void* operator=(void* other);
    int pad[4];
};
}

namespace std {
template <class K, class V>
struct map {
    map() {
        head = _Buyheadnode();
        ((unsigned char*)head)[0x39] = 1;
        *(void**)((char*)head + 4) = head;
        *(void**)head = head;
        *(void**)((char*)head + 8) = head;
        size = 0;
    }
    static void* _Buyheadnode();
    ~map();
    void* unk0;
    void* head;
    unsigned int size;
};
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};
template <class T>
struct vector {
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

class PlotDestinationMap {
public:
    PlotDestinationMap(std::vector<std::wstring> v0);

    std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > map;
    std::wstring defaultKey;
    std::vector<std::wstring> defaultValue;
};

// FUNCTION: 0x006F6210
PlotDestinationMap::PlotDestinationMap(std::vector<std::wstring> v0)
    : defaultValue(0)
{
    ((ECBase::ECDynArray<ECBase::ECString>&)defaultValue).operator=(&v0);
}
