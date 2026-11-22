// Candidate for 0x007F0050 ConversationLine::GetAnimation.

#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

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
    Gff4::Field* field = reader->GetTemplateView(view)->FindFieldById(0x2fb5);
    reader->ReadDword((unsigned int*)field, &value);
}
