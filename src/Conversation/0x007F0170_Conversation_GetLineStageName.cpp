extern unsigned short DAT_00adef14;

namespace Gff4 {
class StructReader {
public:
    void * GetTemplateView(void* out);
    void * ReadStringPtr(void* field, void* defaultValue);
    int pad[4];
};
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
}

class Conversation {
public:
    char pad0[0x20];
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void * GetLineStageName(int lineIndex);
};

// FUNCTION: 0x007F0170
void * Conversation::GetLineStageName(int lineIndex)
{
    void* defaultValue = &DAT_00adef14;
    int local20[4];
    int local10[4];
    Gff4::StructReader* line = ((Conversation*)((char*)this + 0x20))->GetLine(local20, lineIndex);
    void* field = ((Gff4::TemplateView*)line->GetTemplateView(local10))->FindFieldById(0x2f44);
    return line->ReadStringPtr(field, &defaultValue);
}
