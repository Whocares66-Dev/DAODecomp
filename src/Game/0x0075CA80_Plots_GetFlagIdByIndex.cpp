#define TemplateView LayoutTemplateView
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#undef TemplateView
// Keep the ancillary reader views separate: these verified headers describe
// different views of the same GFF storage.
#define StructReader ListStructReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"
#undef ImageView
#undef StructReader
#define ImageView StructImageView
#define ListReader StructListReader
#include "Gff4/StructReader.h"
#undef ListReader
#undef ImageView

inline void* __cdecl operator new(unsigned int, void* p) { return p; }

class Plots
{
public:
    Gff4::StructReader* GetPlotStruct(void* out, unsigned int index);
    int GetFlagIdByIndex(unsigned int plot, unsigned int index);
};

// FUNCTION: 0x0075CA80
int Plots::GetFlagIdByIndex(unsigned int plot, unsigned int index)
{
    unsigned int* local20[4];
    Gff4::StructReader local30;
    int buf[4];
    int result = -1;
    Gff4::StructReader* sr = (Gff4::StructReader*)GetPlotStruct(&local30, plot);
    void* field = sr->GetTemplateView(buf)->FindFieldById(0x32c8);
    sr->ReadList(local20, field);
    unsigned int* cp = local20[0];
    if (cp != 0)
    {
        unsigned int count = *(volatile unsigned int*)cp;
        if (count > index)
        {
            new (&local30) Gff4::ListStructReader(((Gff4::ListReader*)local20)->GetStructElement(index));
            if (local30.dataPtr != 0)
            {
                plot = 0;
                void* f2 = local30.GetTemplateView(buf)->FindFieldById(0x32c9);
                result = local30.ReadDword((unsigned int*)f2, &plot);
            }
        }
    }
    return result;
}
