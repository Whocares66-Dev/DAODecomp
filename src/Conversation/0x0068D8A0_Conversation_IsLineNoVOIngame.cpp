#include "Conversation.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x0068D8A0
bool Conversation::IsLineNoVOIngame(unsigned int lineIndex)
{
    unsigned char flag = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = (Gff4::StructReader *)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, lineIndex));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x2fb8);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}
