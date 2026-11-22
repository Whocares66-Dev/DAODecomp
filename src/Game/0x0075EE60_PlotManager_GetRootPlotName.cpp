// Keep the legacy string declarations in these headers separate from the
// consolidated string used by LocString.
#define wstring ResourcesWString
#include "Resources.h"
#undef wstring
#define _interlockedbittestandset intrin_interlockedbittestandset
#define _interlockedbittestandreset intrin_interlockedbittestandreset
#define wstring GffReaderWString
#define TemplateView ReaderTemplateView
#include "Gff4/StructReader.h"
#undef TemplateView
#undef wstring
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Gff4/TemplateView.h"
#define STDWSTRING_GS_BUFFER
#include <LocString.h>

inline Resources::~Resources() { Release(); }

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

__forceinline unsigned int ReadPlotDword(Gff4::StructReader* reader, unsigned int id, unsigned int fallback) {
    Gff4::TemplateView view;
    unsigned int* field = (unsigned int*)((Gff4::TemplateView*)reader->GetTemplateView(&view))->FindFieldById(id);
    return reader->ReadDword(field, &fallback);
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
        if (ReadPlotDword(plots.GetPlotStruct(&reader, plotIndex), 0x32de, 0) != 0xe) {
            plots.GetPlotName(plot->plotIndex).CopyTo(&name);
        }
        std::wstring parent = plots.GetParentPlot(plot->plotIndex);
        plot = FindPlot(&parent);
    }
    return name;
}
