// Candidate for 0x0075C3E0 Plots::GetPlotEntryType. Check: python tools/daocheck.py <this file>

#include "Gff4/StructReader.h"

class Plots
{
public:
    void* GetPlotStruct(void* out, unsigned int index);
    unsigned int GetPlotEntryType(unsigned int plotIndex);
};

// FUNCTION: 0x0075C510
unsigned int Plots::GetPlotEntryType(unsigned int plotIndex)
{
    unsigned int defaultValue = 0;
    int plotBuf[4];
    Gff4::StructReader* reader = (Gff4::StructReader*)GetPlotStruct(plotBuf, plotIndex);
    int viewBuf[4];
    Gff4::Field* field = reader->GetTemplateView(viewBuf)->FindFieldById(13022);
    return reader->ReadDword((unsigned int*)field, &defaultValue);
}
