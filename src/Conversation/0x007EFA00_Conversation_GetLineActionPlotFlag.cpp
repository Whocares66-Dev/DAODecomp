namespace Gff4 {
class StructReader {
public:
    void * GetTemplateView(void* out, unsigned int fieldId);
    void GetStructField(StructReader* out, void* field);
    int ReadDword(void* field, unsigned int* defaultValue);
    int pad0[3];
    void * dataPtr;
};
class TemplateView {
public:
    void * FindFieldById();
};
}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    int GetLineActionPlotFlag(unsigned int line);
};

struct PlotScratch {
    int first[4];
    int second[4];
};

// FUNCTION: 0x007EFA00
int Conversation::GetLineActionPlotFlag(unsigned int line)
{
    Gff4::StructReader local30;
    PlotScratch s;
    Gff4::StructReader* reader = GetLine(s.first, line);
    void* view = reader->GetTemplateView(s.second, 0x2fb1);
    void* field = ((Gff4::TemplateView*)view)->FindFieldById();
    reader->GetStructField(&local30, field);
    if (local30.dataPtr != 0) {
        line = 0;
        view = local30.GetTemplateView(s.second, 0x300d);
        field = ((Gff4::TemplateView*)view)->FindFieldById();
        return local30.ReadDword(field, &line);
    }
    return 0;
}
