// Candidate for 0x0075F640 PlotManager::HasFlag.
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

namespace Gff4 {
struct StructReader {
    char* image;
    unsigned int size;
    unsigned int typeIndex;
    char* dataPtr;
    bool IsValid() const { return dataPtr != 0; }
};
}

class Plots {
public:
    void* data;
    int size;
    Plots(void* d, int s) : data(d), size(s) {}
    Gff4::StructReader FindFlagStruct(unsigned int plotIndex, int flagId);
    bool HasFlag(unsigned int plotIndex, int flagId) { return FindFlagStruct(plotIndex, flagId).IsValid(); }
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
    bool HasFlag(void* plotGuid, int flag);
};

// FUNCTION: 0x0075F640
bool PlotManager::HasFlag(void* plotGuid, int flag)
{
    bool result = false;
    PlotRef* plot = FindPlot(plotGuid);
    if (plot != 0 && plot->index != 0xffffffff) {
        Resources r(resources[plot->index]);
        Plots plots(r.Data(), r.Size());
        result = plots.HasFlag(plot->plotIndex, flag);
    }
    return result;
}
