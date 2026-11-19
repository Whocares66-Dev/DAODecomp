// Candidate for 0x004D51F0 Gff4::TemplateView::GetStructSize.

namespace Gff4 {

struct TemplateRecord {
    int unk0;
    int unk4;
    int unk8;
    int structSize;   // +0xC
};

class TemplateView {
public:
    int unk0;
    int unk4;
    TemplateRecord* record;   // +8
    void* fields;             // +0xC

    int GetStructSize();
};

}

// FUNCTION: 0x004D51F0
int Gff4::TemplateView::GetStructSize()
{
    if (record != 0) {
        return record->structSize;
    }
    return 0;
}
