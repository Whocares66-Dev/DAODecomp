#include "PlotManager.h"
#include "Plots.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"

typedef ECBase::ECHashMap<ECBase::ECString, PlotEntry> PlotMap;

static __forceinline const wchar_t* ReadStringField3(Gff4::StructReader& reader, const wchar_t*& defaultValue)
{
    Gff4::TemplateView view;
    void* field = reader.GetTemplateView(&view)->FindFieldById(3);
    return static_cast<const wchar_t*>(reader.ReadStringPtr(field, &defaultValue));
}

inline const wchar_t* Plots::GetPlotTemplateResRef(unsigned int plotIndex)
{
    const wchar_t* defaultValue = 0;
    return ReadStringField3(GetPlotStruct(plotIndex), defaultValue);
}

// FUNCTION: 0x0075CB30
bool PlotManager::GetPlotGuidByResRef(void* resRef, void* guidOut)
{
    ECBase::ECString* ref = static_cast<ECBase::ECString*>(resRef);
    ECBase::ECString* out = static_cast<ECBase::ECString*>(guidOut);
    PlotMap::Cursor cur = plots.First();
    while (cur.second) {
        int resIdx = plots.GetValue(cur).a0;
        if (resIdx != -1) {
            Resources res(resources[resIdx]);
            Plots p(res.Data(), res.Size());
            if (*ref == ECBase::ECString(p.GetPlotTemplateResRef(0))) {
                *out = plots.GetKey(cur);
                return true;
            }
        }
        plots.Next(cur);
    }
    return false;
}
