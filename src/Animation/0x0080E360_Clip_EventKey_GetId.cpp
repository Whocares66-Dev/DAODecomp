#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// StructReader.h carries a minimal TemplateView declaration of its own.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

namespace Clip {
class EventKey : public Gff4::StructReader {
public:
    unsigned int GetId();
};
}

// FUNCTION: 0x0080E360
unsigned int Clip::EventKey::GetId()
{
    int buf[4];
    unsigned int value = 0;
    unsigned int* field = static_cast<unsigned int*>(
        reinterpret_cast<Gff4::TemplateView*>(GetTemplateView(buf))->GetFieldByIndex(1));
    return ReadDword(field, &value);
}
