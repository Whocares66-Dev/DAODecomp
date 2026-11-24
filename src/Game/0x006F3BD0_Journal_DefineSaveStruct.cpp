#include <string.h>
#include "Gff4/Template.h"
// RootedFile's legacy vector declaration is independent of the STL vector.
#define vector RootedFileVector
#include "Gff4/RootedFile.h"
#undef vector



__forceinline void AddFieldInline(Gff4::Template& t, unsigned int id, unsigned int v) {
    typedef void (Gff4::Template::*Declared)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*LegacyABI)(unsigned int, Gff4::FieldType);
    Declared method = &Gff4::Template::AddField;
    (t.*reinterpret_cast<LegacyABI>(method))(id, Gff4::FieldType(v));
}

class Journal {
public:
    static unsigned int DefineSaveStruct(Gff4::RootedFile* file);
};

// FUNCTION: 0x006F3BD0
unsigned int Journal::DefineSaveStruct(Gff4::RootedFile* file)
{
    Gff4::Template d0(0x54534551);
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

    Gff4::Template d1(0x54534450);
    AddFieldInline(d1, 0x4082, 0xe);
    AddFieldInline(d1, 0x4083, 0x8000000e);
    unsigned int id1 = file->AddTemplate(&d1);

    Gff4::Template d2(0x4e494c43);
    AddFieldInline(d2, 0x4086, 4);
    AddFieldInline(d2, 0x4087, 4);
    AddFieldInline(d2, 0x4088, 0);
    unsigned int id2 = file->AddTemplate(&d2);

    Gff4::Template d3(0x564e4f43);
    AddFieldInline(d3, 0x4085, id2 | 0xc0000000);
    unsigned int id3 = file->AddTemplate(&d3);

    Gff4::Template d4(0x554f5247);
    AddFieldInline(d4, 0x408e, 0xe);
    AddFieldInline(d4, 0x408f, 0);
    AddFieldInline(d4, 0x4090, 0);
    AddFieldInline(d4, 0x4091, 2);
    unsigned int id4 = file->AddTemplate(&d4);

    Gff4::Template d5(0x4c4e524a);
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
