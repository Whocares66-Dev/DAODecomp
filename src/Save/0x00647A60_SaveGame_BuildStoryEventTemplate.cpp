#include <string.h>

namespace std {
template<class T> struct vector {
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};

struct Hdr {
    unsigned int id;
    int a, b, c;
    Hdr() { memset(this, 0, 16); }
};

class Template {
public:
    Hdr h;
    std::vector<void*> fields;
    Template(unsigned int i) : fields(0) { h.id = i; }
    void AddField(unsigned int id, TypeWord typeWord);
    void AddField(unsigned int id, unsigned int tw) { AddField(id, TypeWord(tw)); }
};

class RootedFile {
public:
    int AddTemplate(void* templateByValue);
};
}

class SaveGame {
public:
    static unsigned int __stdcall BuildStoryEventTemplate(void* file);
};

// FUNCTION: 0x00647A60
unsigned int __stdcall SaveGame::BuildStoryEventTemplate(void* file)
{
    Gff4::Template tmpl(0x45465353);
    tmpl.AddField(0x424b, 4U);
    tmpl.AddField(0x424c, 4U);
    tmpl.AddField(0x424d, 6U);
    tmpl.AddField(0x424e, 0xeU);
    return ((Gff4::RootedFile*)file)->AddTemplate(&tmpl);
}
