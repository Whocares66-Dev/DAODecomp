// Candidate for 0x007F0050 ConversationLine::GetAnimation.

#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct StructReader {
    TemplateView* GetTemplateView(void* out);
    void ReadDword(void* field, unsigned int* out);
};
}

class Conversation {
public:
    void* GetLine(void* out, unsigned int index);
};

class ConversationLine {
public:
    char pad0[0x20];
    Conversation conversation;
    void GetAnimation(unsigned int index);
};

// FUNCTION: 0x007F0050
void ConversationLine::GetAnimation(unsigned int index)
{
    unsigned int value = 0;
    int line[4];
    int view[4];
    Gff4::StructReader* reader = (Gff4::StructReader*)conversation.GetLine(line, index);
    void* field = reader->GetTemplateView(view)->FindFieldById(0x2fb5);
    reader->ReadDword(field, &value);
}
