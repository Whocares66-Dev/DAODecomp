#include "PlotManager.h"
#include "Plots.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"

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

inline Resources::~Resources() { Release(); }

static __forceinline unsigned int ReadPlotDword(Gff4::StructReader& reader, unsigned int id, unsigned int fallback)
{
    Gff4::TemplateView view;
    void* field = reader.GetTemplateView(&view)->FindFieldById(id);
    return reader.ReadDword(field, &fallback);
}

static __forceinline const wchar_t* ReadPlotString(Gff4::StructReader& reader, unsigned int id, const wchar_t* fallback)
{
    Gff4::TemplateView view;
    void* field = reader.GetTemplateView(&view)->FindFieldById(id);
    return static_cast<const wchar_t*>(reader.ReadStringPtr(field, &fallback));
}

static __forceinline bool PlotsHasFlag(Plots& plots, unsigned int plotIndex, int flagId)
{
    return plots.FindFlagStruct(plotIndex, flagId).dataPtr != 0;
}

namespace std {
template<> void vector<unsigned int>::_Tidy() throw();
}


struct VectorCleanup : std::vector<unsigned int> {
 using std::vector<unsigned int>::_Tidy;
};

static __forceinline void AddSaveField(Gff4::Template& t, unsigned int id, unsigned int word) {
 typedef void (Gff4::Template::*RealMethod)(unsigned int, Gff4::FieldType);
 typedef void (Gff4::Template::*WordMethod)(unsigned int, Gff4::FieldType);
 (t.*reinterpret_cast<WordMethod>(static_cast<RealMethod>(&Gff4::Template::AddField)))(id, Gff4::FieldType(word));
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

// FUNCTION: 0x0075D7F0
unsigned int PlotManager::BuildSaveTemplate(void* registry)
{
 Gff4::Template t2(0x524d4c50);
 Gff4::Template t1(0x4e454c50);
 AddSaveField(t1, 0x4012, 0xe);
 AddSaveField(t1, 0x4013, 4);
 AddSaveField(t1, 0x4014, 4);
 AddSaveField(t1, 0x4015, 4);
 AddSaveField(t1, 0x4016, 4);
 AddSaveField(t2, 0x4011, ((Gff4::RootedFile*)registry)->AddTemplate(&t1) | 0xc0000000);
 AddSaveField(t2, 0x4089, 0x8000000e);
 return ((Gff4::RootedFile*)registry)->AddTemplate(&t2);
}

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

// FUNCTION: 0x0075F160
ECBase::ECString PlotManager::GetRootPlotResRef(void* guid)
{
    ECBase::ECString result;
    PlotEntry* plot = static_cast<PlotEntry*>(FindPlot(guid));
    while (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff) {
        Resources resource(resources[plot->a0]);
        Plots plots(resource.Data(), resource.Size());
        unsigned int plotIndex = static_cast<unsigned int>(plot->a1);
        if (ReadPlotDword(plots.GetPlotStruct(plotIndex), 0x32de, 0) != 0xe) {
            int index2 = plot->a1;
            result.Assign(ReadPlotString(plots.GetPlotStruct(index2), 3, 0));
        }
        ECBase::ECString parent = plots.GetParentPlot(plot->a1);
        plot = static_cast<PlotEntry*>(FindPlot(&parent));
    }
    return result;
}

// FUNCTION: 0x0075F350
bool PlotManager::GetPlotAllowPausing(void* plotGuid)
{
    bool result = false;
    PlotEntry* plot = static_cast<PlotEntry*>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff) {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        result = plots.GetPlotAllowPausing(plot->a1);
    }
    return result;
}

// FUNCTION: 0x0075F420
ECBase::ECString PlotManager::GetFlagName(void* plotGuid, int flagId)
{
    ECBase::ECString ret;
    PlotEntry* p = static_cast<PlotEntry*>(FindPlot(plotGuid));
    unsigned int index;
    if (p != 0 && (index = static_cast<unsigned int>(p->a0)) != 0xffffffff) {
        Resources local(resources[index]);
        ret.Assign(Plots(local.Data(), local.Size()).GetFlagName(p->a1, flagId));
    }
    return ret;
}

// FUNCTION: 0x0075F640
bool PlotManager::HasFlag(void* plotGuid, int flag)
{
    bool result = false;
    PlotEntry* plot = static_cast<PlotEntry*>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff) {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        result = PlotsHasFlag(plots, plot->a1, flag);
    }
    return result;
}

// FUNCTION: 0x0075F710
int PlotManager::GetFlagRewardId(void* plotGuid, int flag)
{
    int result = 0;
    PlotEntry* plot = static_cast<PlotEntry*>(FindPlot(plotGuid));
    if (plot != 0 && static_cast<unsigned int>(plot->a0) != 0xffffffff) {
        Resources r(resources[plot->a0]);
        Plots plots(r.Data(), r.Size());
        result = plots.GetFlagReward(plot->a1, flag);
    }
    return result;
}
