// Candidate for 0x004D51E0 Gff4::TemplateView::GetFieldCount.

namespace Gff4 {

struct TemplateRecord {
    int unk0;
    int fieldCount;   // +4
};

class TemplateView {
public:
    char pad0[8];
    TemplateRecord* record;   // +8
    int GetFieldCount() const;
};

}

// FUNCTION: 0x004D51E0
int Gff4::TemplateView::GetFieldCount() const {
    if (record != 0) {
        return record->fieldCount;
    }
    return 0;
}
