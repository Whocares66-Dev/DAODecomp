// Candidate for 0x006F4080 Journal::SetActivePlot.
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"

class JournalEntry;

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

template<class T> __forceinline T& PlotAt(std::vector<T>& plots, unsigned i)
{
    if (i < plots.size()) return plots[i];
    return ECBase::ECDynArray<T>::s_default;
}

class Journal {
public:
    char pad0[0x58];
    Stub plotList;
    char pad1[0xd8 - 0x58 - 1];
    char activePlot[0x10];
    void RebuildPlotDestinations();
    void SetActivePlot(ECBase::ECString* plotResRef);
};

// FUNCTION: 0x006F4080
void Journal::SetActivePlot(ECBase::ECString* plotResRef)
{
    SmartData::IAttribute* attr = (SmartData::IAttribute*)&activePlot;
    JournalEntry** active = (JournalEntry**)((Stub*)attr)->GetAddress_0xC();
    *active = 0;
    if (plotResRef->size() != 0) {
        std::vector<JournalEntry*>& plots = *(std::vector<JournalEntry*>*)plotList.GetAddress_0xC();
        for (unsigned int i = 0; i < (unsigned int)plots.size(); ++i) {
            if (*plotResRef == *(ECBase::ECString*)((Stub*)((char*)PlotAt(plots, i) + 0x58))->GetAddress_0xC()) {
                *active = PlotAt(plots, i);
                break;
            }
        }
    }
    RebuildPlotDestinations();
    attr->NotifyObservers();
}
