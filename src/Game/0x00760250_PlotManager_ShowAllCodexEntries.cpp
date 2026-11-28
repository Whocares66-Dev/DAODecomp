#include "PlotManager.h"
#include "Plots.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"

typedef ECBase::ECHashMap<ECBase::ECString, PlotEntry> PlotMap;

inline Resources::~Resources()
{
    Release();
}

__declspec(noinline) inline void *Gff4::StructReader::ReadStringPtr(void *field, void *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        int *p = *(int **)GetQword_0x0(buf);
        int *base = (int *)(p[6] + (int)p);
        int offset = (int)dataPtr + ((int *)field)[2] - (int)base;
        return Gff4::ReadStringPtrAt(base, offset);
    }
    return *(void **)defaultValue;
}

inline unsigned int Plots::GetPlotEntryType(unsigned int plotIndex)
{
    unsigned int defaultValue = 0;
    Gff4::StructReader plot;
    Gff4::StructReader *reader = GetPlotStruct(&plot, plotIndex);
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(13022);
    return reader->ReadDword(field, &defaultValue);
}

inline const wchar_t *Plots::GetPlotGuid(unsigned int plotIndex)
{
    const wchar_t *defaultValue = 0;
    Gff4::StructReader plot;
    Gff4::StructReader *reader = GetPlotStruct(&plot, plotIndex);
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(13007);
    return static_cast<const wchar_t *>(reader->ReadStringPtr(field, &defaultValue));
}

static __forceinline void SetPlotFlagStr(PlotManager *self, const ECBase::ECString &guid, int flag, bool value,
                                         bool callScript, unsigned owner)
{
    self->SetPlotFlag(const_cast<ECBase::ECString *>(&guid), flag, value, callScript, owner);
}

// FUNCTION: 0x00760250
void PlotManager::ShowAllCodexEntries()
{
    PlotMap::Cursor cur = plots.First();
    while (cur.second)
    {
        PlotEntry &entry = plots.GetValue(cur);
        if (static_cast<unsigned int>(entry.a0) != 0xffffffff)
        {
            Resources res(resources[entry.a0]);
            Plots p(res.Data(), res.Size());
            unsigned int entryType = p.GetPlotEntryType(entry.a1);
            if (reinterpret_cast<Plots *>(this)->IsCodexType(entryType))
            {
                unsigned int flagIdx = 0;
                int flagId = p.GetFlagIdByIndex(entry.a1, 0);
                if (flagId != -1)
                {
                    do
                    {
                        const wchar_t *guid = p.GetPlotGuid(entry.a1);
                        SetPlotFlagStr(this, guid, flagId, true, false, 0xffffffff);
                        flagId = p.GetFlagIdByIndex(entry.a1, ++flagIdx);
                    } while (flagId != -1);
                }
            }
        }
        plots.Next(cur);
    }
}
