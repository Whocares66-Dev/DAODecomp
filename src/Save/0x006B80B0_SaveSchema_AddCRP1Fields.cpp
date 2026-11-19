namespace Gff4 {
struct TypeWord {
    int v;
    TypeWord(int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};
class Template {
public:
    void AddField(unsigned int id, TypeWord typeWord);
};
}

class SaveGame {
public:
    static unsigned int __cdecl MakeAppearanceHeroTemplate(void* writer);
};

class SaveSchema {
public:
    static void __cdecl AddPartyCreatureFields(void* a, void* b);
    static void __cdecl AddCRP1Fields(void* a, void* b);
};

// FUNCTION: 0x006B80B0
void __cdecl SaveSchema::AddCRP1Fields(void* a, void* b)
{
    SaveSchema::AddPartyCreatureFields(a, b);
    unsigned int v = SaveGame::MakeAppearanceHeroTemplate(b);
    ((Gff4::Template*)a)->AddField(0x3fc0, Gff4::TypeWord(v | 0x40000000));
    ((Gff4::Template*)a)->AddField(0x4236, Gff4::TypeWord(0x80000000));
    ((Gff4::Template*)a)->AddField(0x4237, Gff4::TypeWord(0xe));
    ((Gff4::Template*)a)->AddField(0x4238, Gff4::TypeWord(0xe));
    ((Gff4::Template*)a)->AddField(0x3fcc, Gff4::TypeWord(8));
    ((Gff4::Template*)a)->AddField(0x3fcd, Gff4::TypeWord(8));
    ((Gff4::Template*)a)->AddField(0x3fd0, Gff4::TypeWord(8));
    ((Gff4::Template*)a)->AddField(0x3fd1, Gff4::TypeWord(8));
    ((Gff4::Template*)a)->AddField(0x3fd2, Gff4::TypeWord(8));
    ((Gff4::Template*)a)->AddField(0x3fce, Gff4::TypeWord(8));
    ((Gff4::Template*)a)->AddField(0x3fcf, Gff4::TypeWord(8));
}
