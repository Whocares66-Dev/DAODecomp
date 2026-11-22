// StructReader's legacy embedded view declaration is distinct from the full view.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"
#undef TemplateView
#include "Gff4/TemplateView.h"

class Plots {
public:
    char pad0[0x1C];
    int resourceHandle;
    Gff4::StructReader * GetPlotStruct(void* out, unsigned int index);
    bool GetPlotAllowPausing(unsigned int line);
};

// FUNCTION: 0x0075C5B0
bool Plots::GetPlotAllowPausing(unsigned int line)
{
    unsigned char flag = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = GetPlotStruct(local20, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x32df);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}
