// Candidate for 0x007F00A0 ConversationLine::GetRevertAnim.

namespace Gff4 {
struct TemplateView {
    void* FindFieldById(unsigned int fieldId);
};
struct StructReader {
    void* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
}

class Conversation {
public:
    void* GetLine(void* out, unsigned int index);
};

class ConversationLine {
public:
    char pad0[0x20];
    Conversation conv;
    bool GetRevertAnim(unsigned int param_2);
};

// FUNCTION: 0x007F00A0
bool ConversationLine::GetRevertAnim(unsigned int param_2)
{
    unsigned char local_21 = 0;
    int local_20[4];
    int local_10[4];
    Gff4::StructReader* reader = (Gff4::StructReader*)conv.GetLine(local_20, param_2);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local_10))->FindFieldById(0x2fb9);
    unsigned char v = reader->ReadByte(field, &local_21);
    return v != 0;
}
