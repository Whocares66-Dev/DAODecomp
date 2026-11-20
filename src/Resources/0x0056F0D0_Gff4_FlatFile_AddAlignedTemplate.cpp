namespace Gff4 {
struct Template {
    int pad[1];
};
}

namespace std {
template <class T>
struct vector {
    vector(const vector& other) throw();
    void _Tidy() throw();
    int pad[4];
};

template <>
struct vector<void*> {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace Gff4 {

struct AlignedDef {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int count;
    std::vector<Template> v;
};

class File {
public:
    void* MakeAlignedStruct(void* out, AlignedDef def);
};

class FlatFile {
public:
    int AddSortedTemplate(const unsigned int* def);
    int AddAlignedTemplate(const AlignedDef* def);
};
}

// FUNCTION: 0x0056F0D0
int Gff4::FlatFile::AddAlignedTemplate(const AlignedDef* def)
{
    unsigned int out[4];
    void* r = ((File*)this)->MakeAlignedStruct(out, *def);
    std::vector<void*> local;
    return AddSortedTemplate((const unsigned int*)r);
}
