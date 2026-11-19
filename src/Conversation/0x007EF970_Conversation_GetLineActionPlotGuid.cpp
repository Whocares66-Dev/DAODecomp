namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById();
};
class StructReader {
public:
    void * GetTemplateView(void* out, unsigned int fieldId);
    void GetStructField(void* out, void* field);
    void * ReadStringPtr(void* field, void* defaultValue);
    int pad[4];
};
}

extern unsigned int DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void * GetLineActionPlotGuid(unsigned int line);
};

struct PlotGuidLocals {
    int local20[4];
    int local10[4];
};

// FUNCTION: 0x007EF970
void * Conversation::GetLineActionPlotGuid(unsigned int line)
{
    PlotGuidLocals l;
    Gff4::StructReader local30;
    Gff4::StructReader* reader = GetLine(l.local20, line);
    void* view = reader->GetTemplateView(l.local10, 0x2fb1);
    void* field = ((Gff4::TemplateView*)view)->FindFieldById();
    reader->GetStructField(&local30, field);
    if (local30.pad[3] != 0) {
        void* defaultValue = &DAT_00adef14;
        view = local30.GetTemplateView(l.local10, 0x300c);
        field = ((Gff4::TemplateView*)view)->FindFieldById();
        return local30.ReadStringPtr(field, &defaultValue);
    }
    return &DAT_00adef14;
}
