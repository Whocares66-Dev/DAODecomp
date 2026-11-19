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
    void* ReadStringPtr(void* field, void* defaultValue);
};
}

extern int DAT_00ADEF14;

class Plots
{
public:
    void FindFlagStruct(Gff4::StructReader* out, unsigned int plotIndex, int flagId);
    void* GetFlagAreaLocationTag(unsigned int plotIndex, int flagId);
};

// FUNCTION: 0x0075C6C0
void* Plots::GetFlagAreaLocationTag(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    int buf[4];
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        flagId = (int)&DAT_00ADEF14;
        void* field = local.GetTemplateView(buf)->FindFieldById(0x32da);
        return local.ReadStringPtr(field, &flagId);
    }
    return &DAT_00ADEF14;
}
