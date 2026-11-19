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
    int unk0;
    int unk4;
    int unk8;
    void* dataPtr;
    TemplateView* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

class Plots
{
public:
    void FindFlagStruct(Gff4::StructReader* out, unsigned int plotIndex, int flagId);
    bool GetFlagEndsPlot(unsigned int plotIndex, unsigned int flagId);
};

// FUNCTION: 0x0075C7D0
bool Plots::GetFlagEndsPlot(unsigned int plotIndex, unsigned int flagId)
{
    struct Locals { Gff4::StructReader reader; int viewBuf[4]; } l;
    FindFlagStruct(&l.reader, plotIndex, flagId);
    if (l.reader.dataPtr != 0)
    {
        ((unsigned char*)&flagId)[0] = 0;
        void* field = l.reader.GetTemplateView(l.viewBuf)->FindFieldById(0x32cd);
        return l.reader.ReadByte(field, (unsigned char*)&flagId) != 0;
    }
    return false;
}
