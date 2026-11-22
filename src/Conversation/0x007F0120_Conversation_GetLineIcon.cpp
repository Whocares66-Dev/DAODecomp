#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    int GetLineIcon(int lineIndex);
};

// FUNCTION: 0x007F0120
int Conversation::GetLineIcon(int lineIndex)
{
    unsigned int value = 0;
    int lineBuf[4];
    int viewBuf[4];
    Gff4::StructReader* line = reinterpret_cast<Conversation*>(&dlgData)->GetLine(lineBuf, lineIndex);
    void* field = reinterpret_cast<Gff4::TemplateView*>(line->GetTemplateView(viewBuf))->FindFieldById(0x2fad);
    return line->ReadDword(static_cast<unsigned int*>(field), &value);
}
