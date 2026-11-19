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
};

class CCCreatureStats {
public:
    static void DefineCPS1Schema(void* templateDef, void* file);
    static unsigned int BuildCPS1Template(void* file);
};

// FUNCTION: 0x0062D6D0
unsigned int CCCreatureStats::BuildCPS1Template(void* file) {
    Gff4::Template t(0x31535043);
    CCCreatureStats::DefineCPS1Schema(&t, file);
    return ((Gff4::RootedFile*)file)->AddTemplate(&t);
}
