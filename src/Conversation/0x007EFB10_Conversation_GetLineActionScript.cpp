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
    int pad0[3];
    void* dataPtr;
};
}

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void * GetLineActionScript(unsigned int line);
};

struct ConvTemps {
    int a[4];
    int b[4];
};

// FUNCTION: 0x007EFB10
void * Conversation::GetLineActionScript(unsigned int line)
{
    ConvTemps t;
    Gff4::StructReader local30;
    Gff4::StructReader* reader = GetLine(t.a, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(t.b, 0x2fb1))->FindFieldById();
    reader->GetStructField(&local30, field);
    if (local30.dataPtr != 0) {
        void* defaultValue = &DAT_00adef14;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(t.b, 0x300f))->FindFieldById();
        return local30.ReadStringPtr(field2, &defaultValue);
    }
    return &DAT_00adef14;
}
