#include <string.h>
namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    void* first; void* last; void* end; char allocator;
};
}

namespace Gff4 {
class FieldType {
public:
    unsigned int value;
    FieldType(unsigned int v) : value(v) {}
    FieldType(const FieldType& o) : value(o.value) {}
};

class Template {
public:
    Template(int k) : fields((memset(&templateId, 0, 16), 0)) { templateId = k; }
    ~Template() throw() {}
    unsigned int templateId;
    unsigned int fieldCount;
    int unk8;
    int unkC;
    std::vector<void*> fields;
    void AddField(unsigned int id, FieldType typeWord);
    __forceinline void AddFieldInline(unsigned int id, unsigned int v) { AddField(id, FieldType(v)); }
};

class RootedFile {
public:
    unsigned int AddTemplate(Template* t);
};
}

class Journal {
public:
    static unsigned int DefineSaveStruct(Gff4::RootedFile* file);
};

// FUNCTION: 0x006F3BD0
unsigned int Journal::DefineSaveStruct(Gff4::RootedFile* file)
{
    Gff4::Template d0(0x54534551);
    d0.AddFieldInline(0x407e, 0xe);
    d0.AddFieldInline(0x407b, 0x11);
    d0.AddFieldInline(0x407c, 0x11);
    d0.AddFieldInline(0x407d, 0xe);
    d0.AddFieldInline(0x4080, 0xe);
    d0.AddFieldInline(0x408b, 0);
    d0.AddFieldInline(0x408c, 0xe);
    d0.AddFieldInline(0x409c, 0);
    d0.AddFieldInline(0x409d, 0xe);
    unsigned int id0 = file->AddTemplate(&d0);

    Gff4::Template d1(0x54534450);
    d1.AddFieldInline(0x4082, 0xe);
    d1.AddFieldInline(0x4083, 0x8000000e);
    unsigned int id1 = file->AddTemplate(&d1);

    Gff4::Template d2(0x4e494c43);
    d2.AddFieldInline(0x4086, 4);
    d2.AddFieldInline(0x4087, 4);
    d2.AddFieldInline(0x4088, 0);
    unsigned int id2 = file->AddTemplate(&d2);

    Gff4::Template d3(0x564e4f43);
    d3.AddFieldInline(0x4085, id2 | 0xc0000000);
    unsigned int id3 = file->AddTemplate(&d3);

    Gff4::Template d4(0x554f5247);
    d4.AddFieldInline(0x408e, 0xe);
    d4.AddFieldInline(0x408f, 0);
    d4.AddFieldInline(0x4090, 0);
    d4.AddFieldInline(0x4091, 2);
    unsigned int id4 = file->AddTemplate(&d4);

    Gff4::Template d5(0x4c4e524a);
    d5.AddFieldInline(0x4079, id0 | 0xc0000000);
    d5.AddFieldInline(0x407a, id0 | 0xc0000000);
    d5.AddFieldInline(0x408a, id0 | 0xc0000000);
    d5.AddFieldInline(0x4081, id1 | 0xc0000000);
    d5.AddFieldInline(0x4084, id3 | 0xc0000000);
    d5.AddFieldInline(0x407f, 0x11);
    d5.AddFieldInline(0x407e, 0xe);
    d5.AddFieldInline(0x408d, id4 | 0xc0000000);
    return file->AddTemplate(&d5);
}
