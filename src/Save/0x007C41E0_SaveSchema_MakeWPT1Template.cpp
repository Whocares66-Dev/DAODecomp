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
struct Template {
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

class CCObject {
public:
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);
    static void __cdecl SaveSchema_Orientation(Gff4::Template* builder, int unused);
    static void __cdecl SaveSchema_Active(void* builder, int unused);
};

class SaveSchema {
public:
    static void* __cdecl MakeWPT1Template(void* writer);
};

// FUNCTION: 0x007C41E0
void* __cdecl SaveSchema::MakeWPT1Template(void* writer)
{
    Gff4::Template t(0x31545057);
    CCObject::SaveSchema_IdTagPosition(&t, (int)writer);
    CCObject::SaveSchema_Orientation(&t, (int)writer);
    CCObject::SaveSchema_Active(&t, (int)writer);
    t.AddField(0x4146, 0U);
    t.AddField(0x4147, 0U);
    t.AddField(0x4149, 4U);
    t.AddField(0x4148, 0xeU);
    t.AddField(0x414a, 0x11U);
    return (void*)((Gff4::RootedFile*)writer)->AddTemplate(&t);
}
