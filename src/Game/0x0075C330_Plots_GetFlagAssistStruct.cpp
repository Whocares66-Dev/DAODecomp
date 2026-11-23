#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"

inline void* operator new(size_t, void* p) { return p; }

class Plots
{
public:
    Gff4::StructReader *FindFlagStruct(void *out, unsigned int plotIndex, int flagId);
    void *GetFlagAssistStruct(void *out, unsigned int plotIndex, int flagId, unsigned int index);
};

// FUNCTION: 0x0075C330
void *Plots::GetFlagAssistStruct(void *out, unsigned int plotIndex, int flagId, unsigned int index)
{
    struct Locals
    {
        Gff4::ListReader list;
        Gff4::StructReader found;
        Gff4::TemplateView view;
    } l;
    Gff4::StructReader *reader = FindFlagStruct(&l.found, plotIndex, flagId);
    void *field = reinterpret_cast<Gff4::TemplateView*>(reader->GetTemplateView(&l.view))->FindFieldById(0x32db);
    reader->ReadList(&l.list, field);
    __assume(out != 0);
    new(out) Gff4::StructReader(l.list.GetStructElement(index));
    return out;
}
