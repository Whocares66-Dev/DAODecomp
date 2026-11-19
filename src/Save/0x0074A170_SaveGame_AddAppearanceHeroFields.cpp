namespace Gff4 {
struct FieldType {
    unsigned int word;
    FieldType(unsigned int w) : word(w) {}
    FieldType(const FieldType& o) : word(o.word) {}
};
class Template {
public:
    void AddField(unsigned int id, FieldType typeWord);
};
}

class SaveGame {
public:
    static void __cdecl AddAppearancePoolFields(void* tmpl, void* writer);
    static void __cdecl AddAppearanceHeroFields(void* tmpl, void* writer);
};

// FUNCTION: 0x0074A170
void __cdecl SaveGame::AddAppearanceHeroFields(void* tmpl, void* writer)
{
    AddAppearancePoolFields(tmpl, writer);
    reinterpret_cast<Gff4::Template*>(tmpl)->AddField(0x3fc8, Gff4::FieldType(0xe));
}
