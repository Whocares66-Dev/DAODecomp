#include <string.h>
namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

struct Gff4 {
    struct Hdr {
        unsigned int id;
        int a, b, c;
        Hdr() { memset(this, 0, 16); }
    };
    struct Template {
        Hdr h;
        std::vector<void*> fields;
        Template(unsigned int i) : fields(0) { h.id = i; }
    };
    struct RootedFile {
        int AddTemplate(Template* templateByValue);
    };
    void DefineSaveprofileAddinStructFields(Template* builder, void* file);
    int DefineSaveprofileAddinStruct(void* file);
};

// FUNCTION: 0x00488F80
int Gff4::DefineSaveprofileAddinStruct(void* file)
{
    Template t(0x4e494441);
    DefineSaveprofileAddinStructFields(&t, file);
    int r = ((RootedFile*)file)->AddTemplate(&t);
    return r;
}
