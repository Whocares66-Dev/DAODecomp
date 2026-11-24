#include "ECBase/ECString.h"
#define DAO_ADOPT_AREA_LOAD_TYPES  // only Resources itself: Resources.h's stand-in string and types step aside
#include "Resources.h"  // verified class header (tools/adopt.py)
#define LOCSTRING_ASSIGN
// Resources.h supplies the compatible string layout (including its GS buffer).
#include <LocString.h>

void __cdecl _invalid_parameter_noinfo();

inline Resources::~Resources() { Release(); }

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
    LocString GetPlotName(unsigned int plotIndex);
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
    LocString GetPlotName(void* plotGuid);
};

// FUNCTION: 0x0075ED50
LocString PlotManager::GetPlotName(void* plotGuid)
{
    LocString name;
    PlotRef* plot = FindPlot(plotGuid);
    if (plot != 0 && plot->index != 0xffffffff) {
        Resources r(resources[plot->index]);
        Plots plots(r.Data(), r.Size());
        name = plots.GetPlotName(plot->plotIndex);
    }
    return name;
}
