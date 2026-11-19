namespace std {
template<class T>
struct vector {
    int pad[4];
    vector(unsigned int n = 0);
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

namespace Gff4 {
struct Template {
    int a, b, c, d;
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
    Gff4::Template value = Gff4::Template();
    std::vector<void*> tmp(0);
    value.d = -1;
    templates.push_back(value);
}
