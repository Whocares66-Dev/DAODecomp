#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


}

class Conversation {
public:
    char pad0[0x28];
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    bool GetLineStageAtCurrentLocation(unsigned int line);
};

// FUNCTION: 0x007EFE40
bool Conversation::GetLineStageAtCurrentLocation(unsigned int line)
{
    unsigned char local21 = 0;
    int local20[4];
    Gff4::StructReader* sr = GetLine(local20, line);
    int local10[4];
    void* field = ((Gff4::TemplateView*)sr->GetTemplateView(local10))->FindFieldById(0x2f48);
    unsigned char v = sr->ReadByte(field, &local21);
    return v != 0;
}
