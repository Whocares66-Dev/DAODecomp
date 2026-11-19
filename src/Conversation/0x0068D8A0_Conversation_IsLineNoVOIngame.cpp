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

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    bool IsLineNoVOIngame(unsigned int lineIndex);
};

// FUNCTION: 0x0068D8A0
bool Conversation::IsLineNoVOIngame(unsigned int lineIndex)
{
    unsigned char flag = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, lineIndex);
    void* view = reader->GetTemplateView(local10, 0x2fb8);
    void* field = ((Gff4::TemplateView*)view)->FindFieldById();
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}
