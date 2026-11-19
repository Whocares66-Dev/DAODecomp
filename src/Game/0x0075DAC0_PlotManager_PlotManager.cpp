#include <string.h>
namespace std {
template <class T>
struct vector {
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
struct wstring { int pad[7]; };
}

struct PlotEntry {
    int a0, a1, a2, a3, a4, a5;
    PlotEntry() { memset(this, 0, sizeof(*this)); }
    PlotEntry(const PlotEntry& o) : a0(o.a0), a1(o.a1), a2(o.a2), a3(o.a3), a4(o.a4), a5(o.a5) {}

};

class PlotManager;
namespace stdext {
template <class K, class V>
struct hash_map {
    int pad[0x28 / 4];
    __forceinline hash_map(PlotManager* pm);
    ~hash_map();
};
}

class PlotManager {
public:
    PlotManager();
    void* InitMapWithDefault(PlotEntry args);
    stdext::hash_map<std::wstring, PlotEntry> plots;
    int pad[0x34 / 4];
    std::vector<int> resources;
};

template <class K, class V>
__forceinline stdext::hash_map<K, V>::hash_map(PlotManager* pm)
{
    PlotEntry e;
    pm->InitMapWithDefault(e);
}

// FUNCTION: 0x0075DAC0
PlotManager::PlotManager() : plots(this), resources()
{
}
