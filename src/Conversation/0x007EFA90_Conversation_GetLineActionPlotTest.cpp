#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    unsigned char GetLineActionPlotTest(unsigned int line);
};

struct PlotTemps {
    int local20[4];
    int local10[4];
};

// FUNCTION: 0x007EFA90
unsigned char Conversation::GetLineActionPlotTest(unsigned int line)
{
    PlotTemps t;
    Gff4::StructReader* reader = GetLine(t.local20, line);
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)reader->GetTemplateView(t.local10))->FindFieldById(0x2fb1);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        unsigned char flag = 1;
        field = (Gff4::Field*)((Gff4::TemplateView*)local30.GetTemplateView(t.local10))->FindFieldById(0x300e);
        return local30.ReadByte(field, &flag);
    }
    return 1;
}
