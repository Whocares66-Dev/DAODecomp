// Candidate for 0x007CFE70 Clip::EventKey::GetString.

#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

namespace Clip {
class EventKey : public Gff4::StructReader {
public:
    const wchar_t* GetString();
};
}

// FUNCTION: 0x007CFE70
const wchar_t* Clip::EventKey::GetString()
{
    int buf[4];
    void* def = 0;
    void* field = ((Gff4::TemplateView*)GetTemplateView((void*)buf))->GetFieldByIndex(3);
    return static_cast<const wchar_t*>(ReadStringPtr(field, &def));
}
