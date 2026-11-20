#include <windows.h>
void __cdecl _invalid_parameter_noinfo();

class Resources {
public:
    void* resource;
    Resources(const Resources& other);
    ~Resources() { Release(); }
    int Size();
    void* Data();
    void Release();
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* first;
    T* last;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& operator[](unsigned i) { if (i < size()) return vec_at(i); return s_default; }
};
}

class Plots {
public:
    void* data;
    int size;
    Plots(void* d, int s) : data(d), size(s) {}
    int GetFlagReward(unsigned int plotIndex, int flagId);
};

struct PlotRef {
    unsigned index;
    unsigned plotIndex;
};

class PlotManager {
public:
    int pad0[0x60 / 4];
    ECBase::ECDynArray<Resources> resources;
    PlotRef* FindPlot(void* key);
    int GetFlagRewardId(void* plotGuid, int flag);
};

// FUNCTION: 0x0075F710
int PlotManager::GetFlagRewardId(void* plotGuid, int flag)
{
    int result = 0;
    PlotRef* plot = FindPlot(plotGuid);
    if (plot != 0 && plot->index != 0xffffffff) {
        Resources r(resources[plot->index]);
        Plots plots(r.Data(), r.Size());
        result = plots.GetFlagReward(plot->plotIndex, flag);
    }
    return result;
}
