// Candidate for 0x00749FA0 SaveGame::AddAppearanceCommonFields.

namespace Gff4 {
class FieldType {
public:
    unsigned int word;
    FieldType(unsigned int w) : word(w) {}
    FieldType(const FieldType& o) : word(o.word) {}
};
class Template {
public:
    void AddField(unsigned int id, FieldType type);
};
}

// FUNCTION: 0x00749FA0
void __cdecl AddAppearanceCommonFields(Gff4::Template* tmpl, void* writer)
{
    tmpl->AddField(0x3fc4, Gff4::FieldType(8));
    tmpl->AddField(0x3fc5, Gff4::FieldType(0));
    tmpl->AddField(0x3fc6, Gff4::FieldType(0x80000000));
}
