#include "ECBase/ECString.h"
#define DAO_ADOPT_AREA_LOAD_TYPES  // only Resources itself: Resources.h's stand-in string and types step aside
#include "Resources.h"  // verified class header (tools/adopt.py)
#define LOCSTRING_ASSIGN
// Resources.h provides the compatible VC2005 wide-string layout.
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
    LocString GetFlagJournalText(unsigned int plotIndex, int flagId);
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
    LocString GetFlagJournalText(void* plotGuid, int flagId);
};

// FUNCTION: 0x0075F520
LocString PlotManager::GetFlagJournalText(void* plotGuid, int flagId)
{
    LocString text;
    PlotRef* plot = FindPlot(plotGuid);
    if (plot != 0 && plot->index != 0xffffffff) {
        Resources r(resources[plot->index]);
        Plots plots(r.Data(), r.Size());
        text = plots.GetFlagJournalText(plot->plotIndex, flagId);
    }
    return text;
}
