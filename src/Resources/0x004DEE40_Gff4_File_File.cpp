#include "Gff4/Template.h"
#include <string.h>

namespace std {
template<> class vector<Gff4::FieldEntry, allocator<Gff4::FieldEntry> > {
public:
    int pad[4];
    void _Tidy() throw();
};
template<> class vector<Gff4::Template, allocator<Gff4::Template> > {
public:
    int pad[4];
    vector(unsigned int n = 0);
    void push_back(const Gff4::Template& v);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

inline Gff4::Template::Template(unsigned int id)
    : unkC((memset(this, 0, 12), Z())), fields(0)
{
    if (id != 0) templateId = id;
}

namespace Gff4 {
// Supply cleanup for the temporary's field storage without changing Template's layout.
struct FileTemplate : Template {
    FileTemplate() : Template(0) {}
    ~FileTemplate() throw() { reinterpret_cast<std::vector<FieldEntry>*>(&fields)->_Tidy(); }
};
class File {
public:
    File();
    struct {
        int m0, m1, m2, m3, m4, m5, m6;
    } head;
    std::vector<Template> templates;
};
}

// FUNCTION: 0x004DEE40
Gff4::File::File() : head(), templates(0)
{
    head.m0 = 0x20464647;
    head.m1 = 0x302e3456;
    head.m2 = 0x20204350;
    Gff4::FileTemplate value;
    value.unkC.v = -1;
    templates.push_back(value);
}

