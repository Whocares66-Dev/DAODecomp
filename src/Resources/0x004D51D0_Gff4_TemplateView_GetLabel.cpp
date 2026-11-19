// Candidate for 0x004D51D0 Gff4::TemplateView::GetLabel.

namespace Gff4 {

class TemplateView {
public:
    char pad0[8];
    int* record;   // +8: pointer to 16-byte template record; dword 0 is the label
    int GetLabel();
};

}

// FUNCTION: 0x004D51D0
int Gff4::TemplateView::GetLabel()
{
    if (record != 0)
        return *record;
    return -1;
}
