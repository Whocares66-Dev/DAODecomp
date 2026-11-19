// Candidate for 0x004D5200 Gff4::TemplateView::GetFieldByIndex.

namespace Gff4 {

struct TemplateRecord {
    int unk0;
    int fieldCount;   // +4
};

class TemplateView {
public:
    int unk0;
    int unk4;
    TemplateRecord* record;   // +8
    void* fields;             // +0xC

    int GetFieldCount() const;
    void* GetFieldByIndex(int index);
};

}

// FUNCTION: 0x004D5200
void* Gff4::TemplateView::GetFieldByIndex(int index)
{
    if (record != 0) {
        char* base = (char*)fields;
        if (base != 0) {
            int count = GetFieldCount();
            if ((unsigned)index < (unsigned)count) {
                return base + index * 12;
            }
        }
    }
    return 0;
}

__declspec(noinline) int Gff4::TemplateView::GetFieldCount() const {
    if (record != 0) {
        return record->fieldCount;
    }
    return 0;
}
