#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
namespace std {
template <>
class vector<Gff4::Template, allocator<Gff4::Template> > {
public:
    vector() {}
    vector(const vector&);
    vector& operator=(const vector&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    static Gff4::Template s_default;
    void* first;
    void* last;
    void* end;
    int pad;
};
}

void __cdecl _invalid_parameter_noinfo();

namespace Gff4 {
struct TemplateArgs {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int count;
    std::vector<Template> fields;
};

class File {
public:
    void* MakeSortedStruct(void* out, TemplateArgs args);
    bool ExpandStructTemplates(unsigned int templateIndex);
    char pad0[0x20];
    std::vector<Template> templates;
    int SetRootTemplate(void* templateByValue);
};
}

// FUNCTION: 0x004DE780
int Gff4::File::SetRootTemplate(void* templateByValue)
{
    unsigned int out[4];
    unsigned int* p = (unsigned int*)MakeSortedStruct(out, *(TemplateArgs*)templateByValue);
    {
        std::vector<Template> local;
        Gff4::Template* t = (Gff4::Template*)templates.first;
        if (t == 0 || ((int)((char*)templates.last - (char*)t) >> 5) == 0) {
            t = &std::vector<Gff4::Template>::s_default;
        } else {
            if (!((unsigned int)((int)((char*)templates.last - (char*)t) >> 5) > 0)) {
                _invalid_parameter_noinfo();
            }
            t = (Gff4::Template*)templates.first;
        }
        t->templateId = p[0];
        t->fieldCount = p[1];
        t->unk8 = p[2];
        t->unkC.v = p[3];
        *(std::vector<Template>*)&t->fields = *(std::vector<Template>*)(p + 4);
    }
    ExpandStructTemplates(0);
    return 0;
}
