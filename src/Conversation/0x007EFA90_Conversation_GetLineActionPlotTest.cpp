namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    int pad0[3];
    void * dataPtr;
    void * GetTemplateView(void* out);
    void GetStructField(void* out, void* field);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    unsigned char GetLineActionPlotTest(unsigned int line);
};

struct PlotTemps {
    int local20[4];
    int local10[4];
};

// FUNCTION: 0x007EFA90
unsigned char Conversation::GetLineActionPlotTest(unsigned int line)
{
    Gff4::StructReader local30;
    PlotTemps t;
    Gff4::StructReader* reader = GetLine(t.local20, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(t.local10))->FindFieldById(0x2fb1);
    reader->GetStructField(&local30, field);
    if (local30.dataPtr != 0) {
        unsigned char flag = 1;
        field = ((Gff4::TemplateView*)local30.GetTemplateView(t.local10))->FindFieldById(0x300e);
        return local30.ReadByte(field, &flag);
    }
    return 1;
}
