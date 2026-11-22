#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<> class vector<Gff4::Template, allocator<Gff4::Template> > {
    typedef Gff4::Template T;
public:
    int proxy;
    T* first;
    T* last;
    T* end;
    static T s_default;
    void push_back(const T& v);
    unsigned size() const { if (!first) return 0; return last-first; }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& getAt(unsigned i) { return i < size() ? (*this)[i] : s_default; }
    vector() {} vector(const vector&);
    vector& operator=(const vector&);
    unsigned int FUN_004DBA20(const T* v);
};

template<> class vector<char*, allocator<char*> > {
public:
    int proxy;
    void** first;
    void** last;
    void** end;
    __forceinline vector() {}
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
namespace Gff4 {
struct TemplateArg {
    unsigned templateId;
    int fieldCount;
    unsigned unk8;
    unsigned unkC;
    std::vector<Template> fields;
};
class File {
public:
    int AddBuiltTemplate(const Template* templateByValue);
    Template* MakeSortedStruct(void* out, TemplateArg value);
    bool ExpandStructTemplates(unsigned int templateIndex);
    char pad0[0x1c];
    std::vector<Template> templates;
};
}

// FUNCTION: 0x004DF060
int Gff4::File::AddBuiltTemplate(const Template* templateByValue)
{
    unsigned int sorted[4];
    MakeSortedStruct(sorted, *(const TemplateArg*)templateByValue);
    std::vector<char*> fields;
    unsigned int index = 0;
    unsigned int wanted = sorted[0];
    if (wanted != 0) {
        unsigned int count = templates.size();
        {
            for (index = 0; index < count; ++index) {
                Template* cur = &templates.getAt(index);
                if (cur->templateId == wanted) {
                    Template* dst = &templates.getAt(index);
                    dst->templateId = sorted[0];
                    dst->fieldCount = sorted[1];
                    dst->unk8 = sorted[2];
                    dst->unkC.v = sorted[3];
                    *(std::vector<Template>*)&dst->fields = *(std::vector<Template>*)&fields;
                    ExpandStructTemplates(index);
                    return (int)index;
                }
            }
        }
    }
    unsigned int found;
    {
    unsigned int sorted2[4];
    Template& built = *MakeSortedStruct(sorted2, *(const TemplateArg*)templateByValue);
    std::vector<char*> fields2;
    found = templates.FUN_004DBA20(&built);
    if (found == 0xffffffff) {
        found = templates.size();
        templates.push_back(built);
    }
    }
    ExpandStructTemplates(found);
    return (int)found;
}

