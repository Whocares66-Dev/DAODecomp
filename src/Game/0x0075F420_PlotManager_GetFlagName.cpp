#include "Resources.h"  // verified class header (tools/adopt.py)
namespace std {

}



void __cdecl _invalid_parameter_noinfo();
namespace ECBase {


template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    static T s_default;
    unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& vec_at(unsigned i) { if (!(i < Size())) _invalid_parameter_noinfo(); return first[i]; }
    T& operator[](unsigned int i);
};

template<class T> __forceinline T& ECDynArray<T>::operator[](unsigned int i)
{
    if (i < Size())
        return vec_at(i);
    return s_default;
}
}

class Plots {
public:
    void* data;
    int size;
    Plots(void* d, int s) : data(d), size(s) {}
    const wchar_t* GetFlagName(unsigned int plotIndex, int flagId);
};

struct PlotRef {
    unsigned int index;
    unsigned int plot;
};

class PlotManager {
public:
    int pad0[0x60 / 4];
    ECBase::ECDynArray<Resources> resources;
    PlotRef* FindPlot(void* key);
    std::wstring GetFlagName(void* plotGuid, int flagId);
};

// FUNCTION: 0x0075F420
std::wstring PlotManager::GetFlagName(void* plotGuid, int flagId)
{
    std::wstring ret;
    PlotRef* p = FindPlot(plotGuid);
    unsigned int index;
    if (p != 0 && (index = p->index) != 0xffffffff)
    {
        Resources local(resources[index]);
        ((ECBase::ECString*)&ret)->Assign(Plots(local.Data(), local.Size()).GetFlagName(p->plot, flagId));
    }
    return ret;
}
