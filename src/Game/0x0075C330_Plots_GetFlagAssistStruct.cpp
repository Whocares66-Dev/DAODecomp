namespace Gff4
{
struct TemplateView
{
    int pad[4];
    void *FindFieldById(unsigned int fieldId);
};

struct ListReader
{
    int pad[4];
    void GetStructElement(void *out, unsigned int index);
};

struct StructReader
{
    int pad[4];
    TemplateView *GetTemplateView(void *out);
    void ReadList(void *out, void *field);
};
}

class Plots
{
public:
    Gff4::StructReader *FindFlagStruct(void *out, unsigned int plotIndex, int flagId);
    void *GetFlagAssistStruct(void *out, unsigned int plotIndex, int flagId, unsigned int index);
};

// FUNCTION: 0x0075C330
void *Plots::GetFlagAssistStruct(void *out, unsigned int plotIndex, int flagId, unsigned int index)
{
    struct Locals
    {
        Gff4::ListReader list;
        Gff4::StructReader found;
        Gff4::TemplateView view;
    } l;
    Gff4::StructReader *reader = FindFlagStruct(&l.found, plotIndex, flagId);
    void *field = reader->GetTemplateView(&l.view)->FindFieldById(0x32db);
    reader->ReadList(&l.list, field);
    l.list.GetStructElement(out, index);
    return out;
}
