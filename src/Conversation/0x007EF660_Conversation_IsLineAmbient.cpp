#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

class Conversation {
public:
    char pad0[0x1C];
    int resourceHandle;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    bool IsLineAmbient(unsigned int line);
};

// FUNCTION: 0x007EF660
bool Conversation::IsLineAmbient(unsigned int line)
{
    unsigned char flag = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = GetLine(local20, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x2faf);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}
