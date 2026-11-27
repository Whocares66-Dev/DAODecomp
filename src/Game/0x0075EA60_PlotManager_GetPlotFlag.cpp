#include "PlotManager.h"
#include "Plots.h"

inline Resources::~Resources() { Release(); }

// FUNCTION: 0x0075EA60
bool PlotManager::GetPlotFlag(void* guid, int flag, char runScript, int owner)
{
    PlotEntry* entry = static_cast<PlotEntry*>(FindPlot(guid));
    if (entry) {
        unsigned int idx = static_cast<unsigned int>(entry->a0);
        if (idx == 0xffffffff)
            return reinterpret_cast<Plots*>(this)->GetStoredFlag(reinterpret_cast<const unsigned int*>(&entry->a2), flag);
        Resources res(resources[idx]);
        Plots pl(res.Data(), res.Size());
        const wchar_t* script = pl.GetPlotScript(entry->a1);
        const wchar_t* tmpl = pl.GetPlotTemplateResRef(entry->a1);
        const wchar_t* guidStr = pl.GetPlotGuid(entry->a1);
        int entryType = pl.GetPlotEntryType(entry->a1);
        if (flag > 0x7f) {
            if (script && *script) {
                return reinterpret_cast<Plots*>(this)->RunPlotScript(0x1c, script, tmpl, guidStr, entryType, flag, owner, 0, 0);
            }
        } else {
            if (script && *script && runScript) {
                reinterpret_cast<Plots*>(this)->RunPlotScript(0x1c, script, tmpl, guidStr, entryType, flag, owner, 0, 0);
            }
            return reinterpret_cast<Plots*>(this)->GetStoredFlag(reinterpret_cast<const unsigned int*>(&entry->a2), flag);
        }
    }
    return false;
}
