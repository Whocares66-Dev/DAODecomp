#include <string.h>
#include "Gff4/Template.h"
namespace std { template<> void vector<char>::_Tidy() throw(); }
// RootedFile's legacy vector declaration is independent of the STL vector.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector

inline Gff4::Template::Template(unsigned int k)
    : unkC((memset(&templateId, 0, 16), unkC)), fields(0) { templateId = k; }

struct VectorCleanup : std::vector<char> {
    static __forceinline void Tidy(void* p) {
        reinterpret_cast<VectorCleanup*>(p)->_Tidy();
    }
};

class JournalTemplate : public Gff4::Template {
public:
    JournalTemplate(unsigned int k) : Gff4::Template(k) {}
    ~JournalTemplate() throw() {
        VectorCleanup::Tidy(&fields);
    }
};

struct FieldArgument : Gff4::FieldType {
    FieldArgument(unsigned int v) { value = v; }
    FieldArgument(const FieldArgument& o) { value = o.value; }
};
__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int v) {
    typedef void (Gff4::Template::*Declared)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*LegacyABI)(unsigned int, FieldArgument);
    Declared method = &Gff4::Template::AddField;
    (t.*reinterpret_cast<LegacyABI>(method))(id, FieldArgument(v));
}

class Journal {
public:
    static unsigned int DefineSaveStruct(Gff4::RootedFile* file);
};

// FUNCTION: 0x006F3BD0
unsigned int Journal::DefineSaveStruct(Gff4::RootedFile* file)
{
    JournalTemplate d0(0x54534551);
    AddFieldInline(d0, 0x407e, 0xe);
    AddFieldInline(d0, 0x407b, 0x11);
    AddFieldInline(d0, 0x407c, 0x11);
    AddFieldInline(d0, 0x407d, 0xe);
    AddFieldInline(d0, 0x4080, 0xe);
    AddFieldInline(d0, 0x408b, 0);
    AddFieldInline(d0, 0x408c, 0xe);
    AddFieldInline(d0, 0x409c, 0);
    AddFieldInline(d0, 0x409d, 0xe);
    unsigned int id0 = file->AddTemplate(&d0);

    JournalTemplate d1(0x54534450);
    AddFieldInline(d1, 0x4082, 0xe);
    AddFieldInline(d1, 0x4083, 0x8000000e);
    unsigned int id1 = file->AddTemplate(&d1);

    JournalTemplate d2(0x4e494c43);
    AddFieldInline(d2, 0x4086, 4);
    AddFieldInline(d2, 0x4087, 4);
    AddFieldInline(d2, 0x4088, 0);
    unsigned int id2 = file->AddTemplate(&d2);

    JournalTemplate d3(0x564e4f43);
    AddFieldInline(d3, 0x4085, id2 | 0xc0000000);
    unsigned int id3 = file->AddTemplate(&d3);

    JournalTemplate d4(0x554f5247);
    AddFieldInline(d4, 0x408e, 0xe);
    AddFieldInline(d4, 0x408f, 0);
    AddFieldInline(d4, 0x4090, 0);
    AddFieldInline(d4, 0x4091, 2);
    unsigned int id4 = file->AddTemplate(&d4);

    JournalTemplate d5(0x4c4e524a);
    AddFieldInline(d5, 0x4079, id0 | 0xc0000000);
    AddFieldInline(d5, 0x407a, id0 | 0xc0000000);
    AddFieldInline(d5, 0x408a, id0 | 0xc0000000);
    AddFieldInline(d5, 0x4081, id1 | 0xc0000000);
    AddFieldInline(d5, 0x4084, id3 | 0xc0000000);
    AddFieldInline(d5, 0x407f, 0x11);
    AddFieldInline(d5, 0x407e, 0xe);
    AddFieldInline(d5, 0x408d, id4 | 0xc0000000);
    return file->AddTemplate(&d5);
}
