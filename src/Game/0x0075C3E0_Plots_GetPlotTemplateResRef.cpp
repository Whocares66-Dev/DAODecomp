// Candidate for 0x0075C3E0 Plots::GetPlotTemplateResRef. Check: python tools/daocheck.py <this file>

namespace Gff4
{
    class TemplateView
    {
    public:
        void* FindFieldById(unsigned int fieldId);
    };

    class StructReader
    {
    public:
        TemplateView* GetTemplateView(void* out);
        wchar_t* ReadStringPtr(void* field, void* defaultValue);
    };
}

class Plots
{
public:
    void* GetPlotStruct(void* out, unsigned int index);
    const wchar_t* GetPlotTemplateResRef(unsigned int plotIndex);
};

// FUNCTION: 0x0075C3E0
const wchar_t* Plots::GetPlotTemplateResRef(unsigned int plotIndex)
{
    int defaultValue = 0;
    int plotBuf[4];
    Gff4::StructReader* reader = (Gff4::StructReader*)GetPlotStruct(plotBuf, plotIndex);
    int viewBuf[4];
    void* field = reader->GetTemplateView(viewBuf)->FindFieldById(3);
    return reader->ReadStringPtr(field, &defaultValue);
}
