#include <vector>
#include "Conversation.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)




// FUNCTION: 0x007F1640
void Conversation::MarkLineUsedThisConversation(int line)
{
    unsigned int local24 = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = (Gff4::StructReader *)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, line));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x2fae);
    unsigned int r = reader->ReadDword(static_cast<unsigned int*>(field), &local24);
    if (r == 1) {
        usedLines.push_back(reinterpret_cast<const unsigned int&>(line));
    }
}

