namespace std {
template<class T> class vector {
public:
    void* first;
    void* last;
    void* end;
    void* unk;
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
class RootedFile {
public:
    int AddTemplate(void* templateByValue);
};
}

struct SchemaTag {
    int tag;
    int unk04;
    int unk08;
    int unk0C;
};

struct SchemaHolder {
    SchemaTag t;
    std::vector<void*> v;
    SchemaHolder() : t(), v(0) {
        t.tag = 0x31535243;
    }
};

class CCCreatureStats {
public:
    static void __cdecl SaveSchema_Fields(void* builder, unsigned char flag);
    static unsigned int __cdecl SaveSchema(void* builder);
};

// FUNCTION: 0x0071DE50
unsigned int __cdecl CCCreatureStats::SaveSchema(void* builder)
{
    SchemaHolder h;
    CCCreatureStats::SaveSchema_Fields(&h.t.tag, (unsigned char)(unsigned int)builder);
    return ((Gff4::RootedFile*)builder)->AddTemplate(&h.t.tag);
}
