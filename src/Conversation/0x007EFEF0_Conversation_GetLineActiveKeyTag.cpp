namespace Gff4 {
class StructReader {
public:
    void * GetTemplateView(void* out, unsigned int fieldId);
    void * ReadStringPtr(void* field, void* defaultValue);
    void ReadList(void* out, void* field);
    int pad[4];
};
class TemplateView {
public:
    void * FindFieldById();
};
class ListReader {
public:
    void * GetStructElement(void* out, unsigned int index);
};
}

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void * GetLineActiveKeyTag(unsigned int line, unsigned int index);
};

// FUNCTION: 0x007EFEF0
void * Conversation::GetLineActiveKeyTag(unsigned int line, unsigned int index)
{
    void* defaultValue = &DAT_00adef14;
    int local40[4];
    int local30[4];
    int local50[4];
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = GetLine(local40, line);
    void* view = reader->GetTemplateView(local30, 0x30d4);
    void* field = ((Gff4::TemplateView*)view)->FindFieldById();
    reader->ReadList(local50, field);
    Gff4::StructReader* elem = (Gff4::StructReader*)reinterpret_cast<Gff4::ListReader*>(local50)->GetStructElement(local20, index);
    void* view2 = elem->GetTemplateView(local10, 0x2f46);
    void* field2 = ((Gff4::TemplateView*)view2)->FindFieldById();
    return elem->ReadStringPtr(field2, &defaultValue);
}
