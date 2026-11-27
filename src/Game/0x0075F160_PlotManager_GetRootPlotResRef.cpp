#include "PlotManager.h"
#include "Plots.h"
#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"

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
