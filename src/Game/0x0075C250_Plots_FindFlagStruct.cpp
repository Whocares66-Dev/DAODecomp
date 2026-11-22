// Candidate for 0x0075C250 Plots::FindFlagStruct.

#define TemplateView LegacyTemplateView
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#undef TemplateView
// Isolate the auxiliary declarations supplied by these legacy headers.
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
__forceinline bool Has(const Gff4::ListReader& list, unsigned int i) { return list.first != 0 && i < *list.first; }

class Plots
{
public:
    void* GetPlotStruct(void* out, unsigned int index);
    void* FindFlagStruct(void* out, unsigned int plotIndex, int flagId);
};

// FUNCTION: 0x0075C250
void* Plots::FindFlagStruct(void* out, unsigned int plotIndex, int flagId)
{
    Gff4::StructReader reader;
    Gff4::StructReader* sr = (Gff4::StructReader*)GetPlotStruct(&reader, plotIndex);
    int buf[4];
    void* field = sr->GetTemplateView(buf)->FindFieldById(0x32c8);
    Gff4::ListReader list;
    sr->ReadList(&list, field);
    int target = flagId;
    unsigned int i;
    for (i = 0; Has(list, i); i++)
    {
        new (&reader) Gff4::ListStructReader(list.GetStructElement(i));
        plotIndex = 0;
        void* f = reader.GetTemplateView(buf)->FindFieldById(0x32c9);
        if (reader.ReadDword((unsigned int*)f, &plotIndex) == target)
        {
            *(Gff4::StructReader*)out = reader;
            return out;
        }
    }
    *(unsigned int*)((char*)out + 8) = 0;
    *(unsigned int*)out = 0;
    *(unsigned int*)((char*)out + 4) = 0;
    *(unsigned int*)((char*)out + 0xc) = 0;
    return out;
}
