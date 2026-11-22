#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
namespace std {
template<> class vector<Gff4::Template, allocator<Gff4::Template> > {
public:
    vector() {}
    vector(const vector& other) throw();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}namespace Gff4 {

struct TemplateArg {
    unsigned int v[4];
    std::vector<Template> list;
};

class File {
public:
    int DefineRootTemplate(TemplateArg* templateByValue);
    void* BuildTemplate(void* out, TemplateArg templateByValue);
    int SetRootTemplate(void* templateByValue);
    char pad0[0x1c];
    std::vector<Template> templates;
};
}

// FUNCTION: 0x004DEA20
int Gff4::File::DefineRootTemplate(TemplateArg* templateByValue)
{
    int out[4];
    void* t = BuildTemplate(out, *templateByValue);
    std::vector<Template> local_1c;
    return SetRootTemplate(t);
}
