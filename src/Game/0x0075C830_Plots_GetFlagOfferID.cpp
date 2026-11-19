// Candidate for 0x0075C830 Plots::GetFlagOfferID.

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
    void* GetFlagOfferID(unsigned int plot, unsigned int flag);
};

// FUNCTION: 0x0075C830
void* Plots::GetFlagOfferID(unsigned int plot, unsigned int flag)
{
    Gff4::StructReader local;
    int buf[4];
    FindFlagStruct(&local, plot, flag);
    if (local.dataPtr != 0)
    {
        flag = (int)&DAT_00ADEF14;
        void* field = local.GetTemplateView(buf)->FindFieldById(0x32e0);
        return local.ReadStringPtr(field, &flag);
    }
    return &DAT_00ADEF14;
}
