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

class Command {
public:
    static int __cdecl BuildSaveTemplate(void* builder);
};

class SubAction {
public:
    static int __cdecl BuildSaveTemplate(void* builder);
};

class CurrentActionQueue {
public:
    static int __cdecl BuildSaveTemplate(void* builder);
};

// FUNCTION: 0x00746770
int __cdecl CurrentActionQueue::BuildSaveTemplate(void* builder)
{
    Gff4::Template tmpl(0x31514143);
    tmpl.AddField(0x4150, Command::BuildSaveTemplate(builder) | 0x60000000);
    tmpl.AddField(0x415a, SubAction::BuildSaveTemplate(builder) | 0xc0000000);
    return ((Gff4::RootedFile*)builder)->AddTemplate(&tmpl);
}
