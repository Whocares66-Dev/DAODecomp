#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
namespace Gff4 {


}

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void * GetLineSlideShowTexture(int lineIndex);
};

// FUNCTION: 0x007F01C0
void * Conversation::GetLineSlideShowTexture(int lineIndex)
{
    void* defaultValue = &DAT_00adef14;
    int local20[4];
    int local10[4];
    Gff4::StructReader* r = reinterpret_cast<Conversation*>(&dlgData)->GetLine(local10, lineIndex);
    unsigned int fieldId = 0x2fba;
    void* field = ((Gff4::TemplateView*)r->GetTemplateView(local20))->FindFieldById(fieldId);
    return r->ReadStringPtr(field, &defaultValue);
}
