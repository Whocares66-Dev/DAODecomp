#define STDWSTRING_GS_BUFFER
#include <LocString.h>

class Resources {
public:
    void* resource;
    Resources(const Resources&);
    ~Resources() { Release(); }
    int Size();
    void* Data();
    void Release();
};

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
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
class TemplateView {
public:
    int unk0[4];
    unsigned int* FindFieldById(unsigned int);
};
class StructReader {
public:
    int unk0[4];
    TemplateView* GetTemplateView(void*);
    unsigned int ReadDword(unsigned int*, unsigned int*);
    __forceinline unsigned int ReadDwordById(unsigned int id, unsigned int fallback) {
        TemplateView view;
        unsigned int* field = GetTemplateView(&view)->FindFieldById(id);
        return ReadDword(field, &fallback);
    }
};
}

class Plots {
public:
    void* data;
    int size;
    Plots(void* d, int s) : data(d), size(s) {}
    Gff4::StructReader* GetPlotStruct(void*, unsigned int);
    LocString GetPlotName(unsigned int);
    std::wstring GetParentPlot(unsigned int);
};

struct PlotRef { unsigned index, plotIndex; };

class PlotManager {
public:
    int pad0[0x60 / 4];
    ECBase::ECDynArray<Resources> resources;
    PlotRef* FindPlot(void*);
    LocString GetRootPlotName(void* guid);
};

// FUNCTION: 0x0075EE60
LocString PlotManager::GetRootPlotName(void* guid)
{
    LocString name;
    PlotRef* plot = FindPlot(guid);
    while (plot != 0 && plot->index != 0xffffffff) {
        Resources resource(resources[plot->index]);
        Plots plots(resource.Data(), resource.Size());
        Gff4::StructReader reader;
        unsigned int plotIndex = plot->plotIndex;
        if (plots.GetPlotStruct(&reader, plotIndex)->ReadDwordById(0x32de, 0) != 0xe) {
            plots.GetPlotName(plot->plotIndex).CopyTo(&name);
        }
        std::wstring parent = plots.GetParentPlot(plot->plotIndex);
        plot = FindPlot(&parent);
    }
    return name;
}
