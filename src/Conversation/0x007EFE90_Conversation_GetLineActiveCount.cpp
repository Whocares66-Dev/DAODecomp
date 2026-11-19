namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void * GetTemplateView(void* out);
    void * ReadList(void* out, void* field);
};
}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    unsigned int GetLineActiveCount(unsigned int line);
};

// FUNCTION: 0x007EFE90
unsigned int Conversation::GetLineActiveCount(unsigned int line)
{
    int local20[4];
    int local10[4];
    void* list[4];
    Gff4::StructReader* reader = GetLine(local20, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x30d4);
    reader->ReadList(list, field);
    if (list[0] != 0) {
        return *(unsigned int*)list[0];
    }
    return 0;
}
