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
    int ReadDword(void* field, int* out);
};
}

class Plots
{
public:
    void FindFlagStruct(Gff4::StructReader* out, unsigned int plotIndex, int flagId);
    int GetFlagReward(unsigned int plotIndex, int flagId);
};

// FUNCTION: 0x0075C660
int Plots::GetFlagReward(unsigned int plotIndex, int flagId)
{
    Gff4::StructReader local;
    int buf[4];
    FindFlagStruct(&local, plotIndex, flagId);
    if (local.dataPtr != 0)
    {
        flagId = 0;
        void* field = local.GetTemplateView(buf)->FindFieldById(0x32cb);
        return local.ReadDword(field, &flagId);
    }
    return 0;
}
