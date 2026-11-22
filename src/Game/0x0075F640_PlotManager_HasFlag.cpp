// Candidate for 0x0075F640 PlotManager::HasFlag.
// Avoid the old SDK's incompatible declarations of these unused intrinsics.
#define _interlockedbittestandset reader_interlockedbittestandset
#define _interlockedbittestandreset reader_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Resources.h"  // verified class header (tools/adopt.py)
// The reader header carries its own unused legacy string declaration.
// Isolate it from the Resources string declaration in this translation unit.
#define wstring Gff4HeaderWstring
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef wstring
void __cdecl _invalid_parameter_noinfo();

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
    Gff4::StructReader FindFlagStruct(unsigned int plotIndex, int flagId);
    bool HasFlag(unsigned int plotIndex, int flagId) { return FindFlagStruct(plotIndex, flagId).dataPtr != 0; }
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
