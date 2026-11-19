// Candidate for 0x00815950 Clip::EventKey::GetTarget.

namespace Gff4 {
struct TemplateView {
    int GetFieldByIndex(int index);
};
struct StructReader {
    TemplateView* GetTemplateView(unsigned int* out);
    void ReadDword(int field, unsigned int* out);
};
}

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
    int field = GetTemplateView(&buf[1])->GetFieldByIndex(2);
    ReadDword(field, &buf[0]);
}
