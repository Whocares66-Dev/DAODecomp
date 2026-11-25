#include "Conversation.h"
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


}


// FUNCTION: 0x007EFC70
bool Conversation::IsLineSkip(int line)
{
    unsigned char local21 = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* sr = (Gff4::StructReader *)(GetLine(local20, line));
    void* field = ((Gff4::TemplateView*)sr->GetTemplateView(local10))->FindFieldById(0x2fb6);
    unsigned char v = sr->ReadByte(field, &local21);
    return v != 0;
}
