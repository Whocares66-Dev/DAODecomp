#include "Conversation.h"
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


}

extern unsigned short DAT_00adef14;


// FUNCTION: 0x007F03D0
void* Conversation::GetLineSpeakerTag(int lineIndex)
{
    void* defaultValue = &DAT_00adef14;
    int tmp1[4];
    int tmp2[4];
    Gff4::StructReader* line = (Gff4::StructReader *)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(tmp1, lineIndex));
    void* field = ((Gff4::TemplateView*)line->GetTemplateView(tmp2))->FindFieldById(0x2faa);
    return line->ReadStringPtr(field, &defaultValue);
}
