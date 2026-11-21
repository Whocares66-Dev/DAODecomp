extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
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

template<> class vector<void*> {
public:
    int proxy;
    void** first;
    void** last;
    void** end;
    __forceinline vector() {}
    vector(const vector& o);
    vector& operator=(const vector& o);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
struct Template {
    unsigned int templateId;
    unsigned GetLabel() const { return templateId; }
    int fieldCount;
    unsigned int unk8;
    unsigned int unkC;
    std::vector<Template> fields;
    __forceinline Template() {}
};

class File {
public:
    int AddBuiltTemplate(const Template* templateByValue);
    Template* MakeSortedStruct(void* out, Template value);
    bool ExpandStructTemplates(unsigned int templateIndex);
    char pad0[0x1c];
    std::vector<Template> templates;
};
}

// FUNCTION: 0x004DF060
int Gff4::File::AddBuiltTemplate(const Template* templateByValue)
{
    unsigned int sorted[4];
    MakeSortedStruct(sorted, *templateByValue);
    std::vector<void*> fields;
    unsigned int index = 0;
    unsigned int wanted = sorted[0];
    if (wanted != 0) {
        unsigned int count = templates.size();
        {
            for (index = 0; index < count; ++index) {
                Template* cur = &templates.getAt(index);
                if (cur->GetLabel() == wanted) {
                    Template* dst = &templates.getAt(index);
                    dst->templateId = sorted[0];
                    dst->fieldCount = sorted[1];
                    dst->unk8 = sorted[2];
                    dst->unkC = sorted[3];
                    dst->fields = *(std::vector<Template>*)&fields;
                    ExpandStructTemplates(index);
                    return (int)index;
                }
            }
        }
    }
    unsigned int found;
    {
    unsigned int sorted2[4];
    Template& built = *MakeSortedStruct(sorted2, *templateByValue);
    std::vector<void*> fields2;
    found = templates.FUN_004DBA20(&built);
    if (found == 0xffffffff) {
        found = templates.size();
        templates.push_back(built);
    }
    }
    ExpandStructTemplates(found);
    return (int)found;
}

