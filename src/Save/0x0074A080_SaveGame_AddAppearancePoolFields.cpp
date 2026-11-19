// Candidate for 0x0074A080 SaveGame::AddAppearancePoolFields.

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

class SaveGame {
public:
    static void __cdecl AddAppearanceCommonFields(Gff4::Template* tmpl, void* writer);
    static void __cdecl AddAppearancePoolFields(Gff4::Template* tmpl, void* writer);
};

// FUNCTION: 0x0074A080
void __cdecl SaveGame::AddAppearancePoolFields(Gff4::Template* tmpl, void* writer)
{
    AddAppearanceCommonFields(tmpl, writer);
    tmpl->AddField(0x3fc1, Gff4::FieldType(2));
    tmpl->AddField(0x3fc7, Gff4::FieldType(2));
    tmpl->AddField(0x3fc2, Gff4::FieldType(0));
}
