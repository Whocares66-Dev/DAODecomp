namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void * GetTemplateView(void* out);
    void GetStructField(void* out, void* field);
    void * ReadStringPtr(void* field, void* defaultValue);
    int pad0[3];
    void * dataPtr;
};
}

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void * GetLineConditionScript(unsigned int line);
};

// FUNCTION: 0x007EF850
void * Conversation::GetLineConditionScript(unsigned int line)
{
    Gff4::StructReader local30;
    struct {
        Gff4::StructReader lineOut;
        int view[4];
    } tmp;
    Gff4::StructReader* reader = GetLine(&tmp.lineOut, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(tmp.view))->FindFieldById(0x2fb0);
    reader->GetStructField(&local30, field);
    if (local30.dataPtr != 0) {
        line = (unsigned int)&DAT_00adef14;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(tmp.view))->FindFieldById(0x300f);
        return local30.ReadStringPtr(field2, &line);
    }
    return &DAT_00adef14;
}
