#include "Conversation.h"
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
extern unsigned short DAT_00adef14;

namespace Gff4 {


}


// FUNCTION: 0x007F0170
void* Conversation::GetLineStageName(int lineIndex)
{
    void* defaultValue = &DAT_00adef14;
    int local20[4];
    int local10[4];
    Gff4::StructReader* line = (Gff4::StructReader *)(((Conversation*)((char*)this + 0x20))->GetLine(local20, lineIndex));
    void* field = ((Gff4::TemplateView*)line->GetTemplateView(local10))->FindFieldById(0x2f44);
    return line->ReadStringPtr(field, &defaultValue);
}
