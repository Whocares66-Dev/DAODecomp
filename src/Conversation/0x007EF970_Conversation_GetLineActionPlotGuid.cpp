#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

extern unsigned int DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void * GetLineActionPlotGuid(unsigned int line);
};

struct PlotGuidLocals {
    int local20[4];
    int local10[4];
};

// FUNCTION: 0x007EF970
void * Conversation::GetLineActionPlotGuid(unsigned int line)
{
    PlotGuidLocals l;
    Gff4::StructReader* reader = GetLine(l.local20, line);
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)reader->GetTemplateView(l.local10))->FindFieldById(0x2fb1);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        void* defaultValue = &DAT_00adef14;
        field = (Gff4::Field*)((Gff4::TemplateView*)local30.GetTemplateView(l.local10))->FindFieldById(0x300c);
        return local30.ReadStringPtr(field, &defaultValue);
    }
    return &DAT_00adef14;
}
