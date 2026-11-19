namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void * GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

class Conversation {
public:
    char pad0[0x28];
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    bool GetLineStageAtCurrentLocation(unsigned int line);
};

// FUNCTION: 0x007EFE40
bool Conversation::GetLineStageAtCurrentLocation(unsigned int line)
{
    unsigned char local21 = 0;
    int local20[4];
    Gff4::StructReader* sr = GetLine(local20, line);
    int local10[4];
    void* field = ((Gff4::TemplateView*)sr->GetTemplateView(local10))->FindFieldById(0x2f48);
    unsigned char v = sr->ReadByte(field, &local21);
    return v != 0;
}
