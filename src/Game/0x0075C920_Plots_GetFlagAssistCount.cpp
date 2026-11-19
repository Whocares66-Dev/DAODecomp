// Candidate for 0x0075C920 Plots::GetFlagAssistCount.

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
    void ReadList(void** list, void* field);
};
}

class Plots
{
public:
    Gff4::StructReader* FindFlagStruct(void* out, unsigned int plotIndex, int flagId);
    int GetFlagAssistCount(unsigned int plot, int flag);
};

// FUNCTION: 0x0075C920
int Plots::GetFlagAssistCount(unsigned int plot, int flag)
{
    void* list[4];
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = FindFlagStruct(local20, plot, flag);
    void* field = reader->GetTemplateView(local10)->FindFieldById(0x32db);
    reader->ReadList(list, field);
    if (list[0] != 0)
        return *(int*)list[0];
    return 0;
}

