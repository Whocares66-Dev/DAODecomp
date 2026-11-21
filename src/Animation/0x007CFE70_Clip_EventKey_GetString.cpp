// Candidate for 0x007CFE70 Clip::EventKey::GetString.

#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct StructReader {
    TemplateView* GetTemplateView(void* out);
    const wchar_t* ReadStringPtr(void* field, void* defaultValue);
};
}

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
    void* field = GetTemplateView((void*)buf)->GetFieldByIndex(3);
    return ReadStringPtr(field, &def);
}
