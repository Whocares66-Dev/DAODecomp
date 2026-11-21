#include <string.h>
namespace std { template<class T> struct vector { int pad[4]; vector(unsigned n); void _Tidy() throw(); ~vector() { _Tidy(); } }; }

namespace Gff4 {
struct FieldType { unsigned kind; FieldType(unsigned k) { kind = k; } };
struct Template {
    struct Header { unsigned unk0, fieldCount, unk8, unkC; Header() { memset(this, 0, 16); } } header;
    std::vector<void*> fields;
    Template() : fields(0) { header.unk0 = 0; }
    void AddField(unsigned id, FieldType type);
};
struct RootedFile {
    int DefineRootTemplate(Template* t);
    bool CommitRootBlock();
};
}

// Keep the implicit FieldType conversion inside an inline forwarding helper.
__forceinline void AddMetaField(Gff4::Template& t, unsigned id, unsigned k) { t.AddField(id, k); }
struct SaveGame {
    static unsigned char __stdcall BuildMetaTemplate(Gff4::RootedFile* file);
};


// FUNCTION: 0x00647710
unsigned char __stdcall SaveGame::BuildMetaTemplate(Gff4::RootedFile* file)
{
    Gff4::Template t;
    AddMetaField(t, 0x41a7, 0xe);
    AddMetaField(t, 0x41a0, 0xe);
    AddMetaField(t, 0x407f, 0xe);
    AddMetaField(t, 0x41a1, 5);
    AddMetaField(t, 0x41a2, 5);
    AddMetaField(t, 0x41a3, 5);
    AddMetaField(t, 0x41a4, 5);
    AddMetaField(t, 0x41a5, 5);
    AddMetaField(t, 0x41a6, 5);
    AddMetaField(t, 0x41a8, 0xe);
    AddMetaField(t, 0x41a9, 0xe);
    AddMetaField(t, 0x41aa, 0xe);
    file->DefineRootTemplate(&t);
    return file->CommitRootBlock();
}


