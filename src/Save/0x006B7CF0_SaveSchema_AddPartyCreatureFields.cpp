#include <string.h>
namespace std {
template<class T> struct vector {
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
namespace Gff4 {
struct FieldType {
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& f) : value(f.value) {}
};
struct Hdr {
    unsigned int templateId;
    int fieldCount, unk8, unkC;
    Hdr() { memset(this, 0, 16); }
};
struct Template {
    Hdr h;
    std::vector<void*> fields;
    Template(unsigned int id) : fields(0) { h.templateId = id; }
    void AddField(unsigned int id, FieldType typeWord);
};
struct RootedFile { int AddTemplate(Template* t); };
}
class CCCreatureStats {
public:
    static unsigned int __cdecl BuildCPS1Template(Gff4::RootedFile* file);
};
class PartyTactics {
public:
    static void __cdecl DefineSaveStructs(Gff4::Template* a, Gff4::RootedFile* b);
};
class SaveSchema {
public:
    static void __cdecl AddCreatureCommonFields(Gff4::Template* a, Gff4::RootedFile* b);
    static void AddObjectNameField(Gff4::Template* builder, Gff4::RootedFile* file);
    static void __cdecl AddPartyCreatureFields(Gff4::Template* a, Gff4::RootedFile* b);
};
__forceinline void AddFieldValue(Gff4::Template* t, unsigned id, unsigned value) { t->AddField(id, Gff4::FieldType(value)); }
// FUNCTION: 0x006B7CF0
void __cdecl SaveSchema::AddPartyCreatureFields(Gff4::Template* a, Gff4::RootedFile* b)
{
    AddCreatureCommonFields(a, b);
    AddObjectNameField(a, b);
    AddFieldValue(a, 0x3f4b, 1);
    AddFieldValue(a, 0x3f98, 5);
    AddFieldValue(a, 0x3f99, 0);
    AddFieldValue(a, 0x3f9a, 0);
    unsigned int v = CCCreatureStats::BuildCPS1Template(b);
    AddFieldValue(a, 0x3f51, v | 0x60000000);
    AddFieldValue(a, 0x4048, 1);
    AddFieldValue(a, 0x41b5, 0);
    PartyTactics::DefineSaveStructs(a, b);
    Gff4::Template local(0x31414d43);
    AddFieldValue(&local, 0x4059, 3);
    unsigned int r = b->AddTemplate(&local);
    AddFieldValue(a, 0x4057, r | 0xc0000000);
    AddFieldValue(a, 0x4058, r | 0xc0000000);
}


