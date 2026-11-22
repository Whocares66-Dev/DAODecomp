#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declarations bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef TemplateView

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * GetVOBank();
};

// FUNCTION: 0x0068CFD0
void * Conversation::GetVOBank()
{
    void* defaultValue = &DAT_00adef14;
    Gff4::StructReader root;
    Gff4::TemplateView tmp;
    reinterpret_cast<Gff4::ImageView*>(reinterpret_cast<char*>(this) + 0x20)->GetRootStructReader(&root);
    void* field = reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(&tmp))->FindFieldById(0x2ee4);
    return root.ReadStringPtr(field, &defaultValue);
}
