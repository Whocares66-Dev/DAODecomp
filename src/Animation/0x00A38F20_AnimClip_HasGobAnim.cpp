#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declarations bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#define ImageView StructReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef TemplateView

class AnimClip {
public:
    bool HasGobAnim();
};

// FUNCTION: 0x00A38F20
bool AnimClip::HasGobAnim()
{
    unsigned char local_21 = 0;
    int local_20[4];
    int local_10[4];
    Gff4::StructReader* r = (Gff4::StructReader*)((Gff4::ImageView*)this)->GetRootStructReader(local_20);
    void* field = ((Gff4::TemplateView*)r->GetTemplateView(local_10))->FindFieldById(0xfa8);
    unsigned char v = r->ReadByte(field, &local_21);
    return v != 0;
}
