namespace std {
template <class T>
struct vector {
    vector() {}
    vector(const vector&);
    vector& operator=(const vector&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    static T s_default;
    void* first;
    void* last;
    void* end;
    int pad;
};
}

void __cdecl _invalid_parameter_noinfo();

namespace Gff4 {

struct Template {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
    std::vector<Template> fields;
};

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
        std::vector<void*> local;
        Gff4::Template* t = (Gff4::Template*)templates.first;
        if (t == 0 || ((int)((char*)templates.last - (char*)t) >> 5) == 0) {
            t = &std::vector<Gff4::Template>::s_default;
        } else {
            if (!((unsigned int)((int)((char*)templates.last - (char*)t) >> 5) > 0)) {
                _invalid_parameter_noinfo();
            }
            t = (Gff4::Template*)templates.first;
        }
        t->a = p[0];
        t->b = p[1];
        t->c = p[2];
        t->d = p[3];
        t->fields = *(std::vector<Template>*)(p + 4);
    }
    ExpandStructTemplates(0);
    return 0;
}

