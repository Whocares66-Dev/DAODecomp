#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct StructReader {
    Gff4::TemplateView* GetTemplateView(void* out);
    unsigned int ReadDword(void* field, unsigned int* out);
};
}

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
    void* field = GetTemplateView(buf)->GetFieldByIndex(1);
    return ReadDword(field, &value);
}
