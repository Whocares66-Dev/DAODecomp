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
    void DefineSaveprofileOfferStructFields(Template* builder, void* file);
    int DefineSaveprofileOfferStruct(void* file);
};

// FUNCTION: 0x004890C0
int Gff4::DefineSaveprofileOfferStruct(void* file)
{
    Template t(0x5246464f);
    DefineSaveprofileOfferStructFields(&t, file);
    int r = ((RootedFile*)file)->AddTemplate(&t);
    return r;
}
