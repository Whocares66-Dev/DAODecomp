namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById();
};
class StructReader {
public:
    void * GetTemplateView(void* out, unsigned int fieldId);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

class Plots {
public:
    char pad0[0x1C];
    int resourceHandle;
    Gff4::StructReader * GetPlotStruct(void* out, unsigned int index);
    bool GetPlotAllowPausing(unsigned int line);
};

// FUNCTION: 0x0075C5B0
bool Plots::GetPlotAllowPausing(unsigned int line)
{
    unsigned char flag = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = GetPlotStruct(local20, line);
    void* view = reader->GetTemplateView(local10, 0x32df);
    void* field = ((Gff4::TemplateView*)view)->FindFieldById();
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}
