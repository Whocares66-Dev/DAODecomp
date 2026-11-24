#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<> class vector<Gff4::Template, allocator<Gff4::Template> > {
public:
    void* proxy;
    Gff4::Template* first;
    Gff4::Template* last;
    Gff4::Template* end;
    vector(unsigned int);
    vector(const vector&);
    vector& operator=(const vector&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    static Gff4::Template s_default;
    unsigned size() const { if (!first) return 0; return (unsigned)(last-first); }
    Gff4::Template& operator[](unsigned i) { if (!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
    Gff4::Template& at(unsigned i) { return i < size() ? (*this)[i] : s_default; }
};
}
namespace Gff4 {
struct FieldFlags {
    unsigned other:29; unsigned flag29:1; unsigned flag30:1; unsigned flag31:1;
    bool IsStruct() const { return flag30 ? true : false; }
    bool IsList() const { return flag29 ? true : false; }
    bool IsRef() const { return flag31 ? true : false; }
};
struct AlignedDef {
    unsigned int templateId;
    unsigned int fieldCount;
    unsigned int unk8;
    unsigned int unkC;
    std::vector<Template> fields;
    AlignedDef(unsigned int id) : templateId(0), fieldCount(0), unk8(0), unkC(0), fields(0) { templateId=id; }
};
class File {
public:
    int pad0[7];
    std::vector<Template> templates;
    AlignedDef BuildTemplate(AlignedDef);
    AlignedDef MakeSortedStruct(AlignedDef);
    bool ExpandStructTemplates(unsigned int);
    __forceinline void Assign(unsigned i, const AlignedDef& sorted) {
        *(AlignedDef*)&templates.at(i) = sorted;
    }
};
}
__forceinline const Gff4::FieldEntry* GetFields(const Gff4::Template* t) {
    const std::vector<Gff4::FieldEntry>& v = reinterpret_cast<const std::vector<Gff4::FieldEntry>&>(t->fields);
    return v.size() != 0 ? &*v.begin() : 0;
}
__forceinline unsigned ReadFieldId(const Gff4::Field* field) { return field->unk0; }
// FUNCTION: 0x004DE0D0
bool Gff4::File::ExpandStructTemplates(unsigned int templateIndex) {
    unsigned count = templates.size();
    unsigned i=0;
    if (i<count) do {
        Template* t = &templates.at(i);
        const FieldEntry* f = GetFields(t);
        TemplateView view;
        view.unk0 = 0;
        view.unk4 = 0;
        view.record = (TemplateRecord*)t;
        view.fields = (void*)f;
        unsigned n = view.GetFieldCount();
        for (unsigned j=0; j<n; ++j) {
            Field* binding = (Field*)view.GetFieldByIndex(j);
            if (*(unsigned short*)&binding->typeWord == templateIndex && ((FieldFlags*)&binding->typeWord)->IsStruct() && !((FieldFlags*)&binding->typeWord)->IsList() && !((FieldFlags*)&binding->typeWord)->IsRef()) {
                unsigned label = view.GetLabel();
                AlignedDef local(label);
                unsigned k=0;
                do {
                    Field* field = (Field*)view.GetFieldByIndex(k);
                    void (Template::*add)(unsigned, TypeWord) = reinterpret_cast<void (Template::*)(unsigned, TypeWord)>(static_cast<void (Template::*)(unsigned, FieldType)>(&Template::AddField));
                    (((Template*)&local)->*add)(ReadFieldId(field), TypeWord(*(TypeWord*)&field->typeWord));
                    ++k;
                } while (k<n);
                Assign(i, MakeSortedStruct(BuildTemplate(local)));
                ExpandStructTemplates(i);
                break;
            }
        }
        ++i;
    } while (i<count);
    return true;
}
