// Candidate for 0x006B7FE0 SaveSchema::AddCRL1Fields. Check: python tools/daocheck.py <this file>

namespace Gff4 {
struct FieldType {
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};
class Template {
public:
    void AddField(unsigned int id, FieldType typeWord);
};
}

class SaveGame {
public:
    static unsigned int __cdecl MakeAppearancePoolTemplate(void* writer);
};

class SaveSchema {
public:
    static void __cdecl AddPartyCreatureFields(void* a, void* b);
    static void __cdecl AddCRL1Fields(void* a, void* b);
};

// FUNCTION: 0x006B7FE0
void __cdecl SaveSchema::AddCRL1Fields(void* a, void* b)
{
    AddPartyCreatureFields(a, b);
    unsigned int t = SaveGame::MakeAppearancePoolTemplate(b);
    ((Gff4::Template*)a)->AddField(0x3fc0, Gff4::FieldType(t | 0x40000000));
}
