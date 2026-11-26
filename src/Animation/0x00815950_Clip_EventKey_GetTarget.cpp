// Candidate for 0x00815950 Clip::EventKey::GetTarget.

#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"

namespace Clip {
class EventKey : public Gff4::StructReader {
public:
    void GetTarget();
};
}

// FUNCTION: 0x00815950
void Clip::EventKey::GetTarget()
{
    unsigned int buf[5];
    buf[0] = 0;
    void* field = reinterpret_cast<Gff4::TemplateView*>(GetTemplateView(&buf[1]))->GetFieldByIndex(2);
    ReadDword(static_cast<unsigned int*>(field), &buf[0]);
}
