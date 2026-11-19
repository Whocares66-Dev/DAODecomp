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
    char pad0[0x1C];
    int resourceHandle;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    bool IsLineAmbient(unsigned int line);
};

// FUNCTION: 0x007EF660
bool Conversation::IsLineAmbient(unsigned int line)
{
    unsigned char flag = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = GetLine(local20, line);
    void* view = reader->GetTemplateView(local10, 0x2faf);
    void* field = ((Gff4::TemplateView*)view)->FindFieldById();
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}
