// Candidate for 0x0075C250 Plots::FindFlagStruct.

namespace Gff4
{
    class TemplateView
    {
    public:
        void* FindFieldById(unsigned int fieldId);
    };

    struct StructReader
    {
        char* image;
        unsigned int size;
        unsigned int typeIndex;
        char* dataPtr;
        TemplateView* GetTemplateView(void* out);
        void ReadList(void* out, void* field);
        int ReadDword(void* field, unsigned int* out);
    };

    class ListReader
    {
    public:
        char* dataPtr;
        unsigned int unk4;
        unsigned int unk8;
        unsigned int unkC;
        void GetStructElement(void* out, unsigned int index);
        __forceinline bool Has(unsigned int i) { return dataPtr != 0 && i < *(unsigned int*)dataPtr; }
    };
}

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
    for (i = 0; list.Has(i); i++)
    {
        list.GetStructElement(&reader, i);
        plotIndex = 0;
        void* f = reader.GetTemplateView(buf)->FindFieldById(0x32c9);
        if (reader.ReadDword(f, &plotIndex) == target)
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
