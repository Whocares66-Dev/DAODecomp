#define STDWSTRING_GS_BUFFER
#include <StdWString.h>

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
class ECString : public std::wstring {
public:
    void Assign(const wchar_t* s);
};
}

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
    const wchar_t* GetPlotTemplateResRef(unsigned int plotIndex);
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
    ECBase::ECString GetPlotResRef(void* plotGuid);
};

// FUNCTION: 0x0075F070
ECBase::ECString PlotManager::GetPlotResRef(void* plotGuid)
{
    ECBase::ECString resRef;
    PlotRef* plot = FindPlot(plotGuid);
    if (plot != 0 && plot->index != 0xffffffff) {
        Resources r(resources[plot->index]);
        Plots plots(r.Data(), r.Size());
        resRef.Assign(plots.GetPlotTemplateResRef(plot->plotIndex));
    }
    return resRef;
}
