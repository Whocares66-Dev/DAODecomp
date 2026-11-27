#include "Gff4/File.h"
#include "Gff4/TemplateView.h"

static __forceinline Gff4::TemplateView MakeTemplateView(const Gff4::Template& t)
{
    Gff4::TemplateView v;
    v.unk0 = 0;
    v.unk4 = 0;
    v.record = reinterpret_cast<Gff4::TemplateRecord*>(const_cast<Gff4::Template*>(&t));
    v.fields = const_cast<Gff4::Field*>(t.fields.GetData());
    return v;
}

// FUNCTION: 0x004DA480
bool Gff4::File::WriteHeader(void* out)
{
    unsigned int count = templates.size();
    *static_cast<FileHeader*>(out) = head;
    TemplateRecord* entry = reinterpret_cast<TemplateRecord*>(static_cast<char*>(out) + sizeof(FileHeader));
    Field* cursor = reinterpret_cast<Field*>(static_cast<char*>(out) + sizeof(FileHeader) + count * sizeof(TemplateRecord));
    for (unsigned int i = 0; i < count; ++i) {
        TemplateView v = MakeTemplateView(templates[i]);
        *entry = *v.record;
        entry->unk8 = static_cast<int>(reinterpret_cast<char*>(cursor) - static_cast<char*>(out));
        unsigned int fieldCount = static_cast<unsigned int>(v.GetFieldCount());
        for (unsigned int j = 0; j < fieldCount; ++j) {
            *cursor = *static_cast<Field*>(v.GetFieldByIndex(j));
            ++cursor;
        }
        ++entry;
    }
    return true;
}
