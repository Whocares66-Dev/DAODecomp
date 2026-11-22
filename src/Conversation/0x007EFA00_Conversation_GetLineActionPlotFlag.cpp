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
    int GetLineActionPlotFlag(unsigned int line);
};

struct PlotScratch {
    int first[4];
    int second[4];
};

// FUNCTION: 0x007EFA00
int Conversation::GetLineActionPlotFlag(unsigned int line)
{
    PlotScratch s;
    Gff4::StructReader* reader = GetLine(s.first, line);
    void* field = reinterpret_cast<Gff4::TemplateView*>(reader->GetTemplateView(s.second))->FindFieldById(0x2fb1);
    Gff4::StructReader local30 = reader->GetStructField(static_cast<Gff4::Field*>(field));
    if (local30.dataPtr != 0) {
        line = 0;
        field = reinterpret_cast<Gff4::TemplateView*>(local30.GetTemplateView(s.second))->FindFieldById(0x300d);
        return local30.ReadDword(static_cast<unsigned int*>(field), &line);
    }
    return 0;
}
