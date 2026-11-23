// Candidate for 0x007CFE70 Clip::EventKey::GetString.

#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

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
