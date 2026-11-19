namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
class ListReader {
public:
    void * GetStructElement(void* out, unsigned int index);
};
class StructReader {
public:
    void * GetTemplateView(void* out);
    void ReadList(void* out, void* field);
    int ReadDword(void* field, unsigned int* out);
};
}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    int GetLineActiveValueTag(unsigned int line, unsigned int index);
};

// FUNCTION: 0x007EFF80
int Conversation::GetLineActiveValueTag(unsigned int line, unsigned int index)
{
    unsigned int value = 0;
    int list[4];
    int local40[4];
    int local30[4];
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = GetLine(local40, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local30))->FindFieldById(0x30d4);
    reader->ReadList(list, field);
    Gff4::StructReader* elem = (Gff4::StructReader*)((Gff4::ListReader*)list)->GetStructElement(local20, index);
    void* field2 = ((Gff4::TemplateView*)elem->GetTemplateView(local10))->FindFieldById(0x2f47);
    return elem->ReadDword(field2, &value);
}
