#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    bool IsLineNoVOIngame(unsigned int lineIndex);
};

// FUNCTION: 0x0068D8A0
bool Conversation::IsLineNoVOIngame(unsigned int lineIndex)
{
    unsigned char flag = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, lineIndex);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x2fb8);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}
