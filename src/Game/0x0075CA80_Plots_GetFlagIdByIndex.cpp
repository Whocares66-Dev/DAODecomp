namespace Gff4 {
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
    void* ReadList(void* field, void* valueRef);
    int ReadDword(void* field, unsigned int* out);
};

class ListReader
{
public:
    void GetStructElement(StructReader* out, unsigned int index);
};
}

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
            ((Gff4::ListReader*)local20)->GetStructElement(&local30, index);
            if (local30.dataPtr != 0)
            {
                plot = 0;
                void* f2 = local30.GetTemplateView(buf)->FindFieldById(0x32c9);
                result = local30.ReadDword(f2, &plot);
            }
        }
    }
    return result;
}


