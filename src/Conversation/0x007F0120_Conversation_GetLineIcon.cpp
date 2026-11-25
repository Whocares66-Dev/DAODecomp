#include "Conversation.h"
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x007F0120
int Conversation::GetLineIcon(int lineIndex)
{
    unsigned int value = 0;
    int lineBuf[4];
    int viewBuf[4];
    Gff4::StructReader* line = (Gff4::StructReader *)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(lineBuf, lineIndex));
    void* field = reinterpret_cast<Gff4::TemplateView*>(line->GetTemplateView(viewBuf))->FindFieldById(0x2fad);
    return line->ReadDword(static_cast<unsigned int*>(field), &value);
}
