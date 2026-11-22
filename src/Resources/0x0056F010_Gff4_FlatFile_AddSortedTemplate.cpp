#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
namespace std {
template <class T>
struct vector<T, allocator<T> > {
    vector() {}
    vector(const vector& other) throw();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const void* value);
    int FUN_004DBA20(const void* value);
    void* first;
    void* last;
    void* end;
    int pad;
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

struct OutBuf {
    int v[4];
};

class File {
public:
    void* MakeSortedStruct(void* out, AlignedDef def);
};

class FlatFile {
public:
    char pad0[0x1c];
    std::vector<Template> templates;
    int AddSortedTemplate(const unsigned int* def);
};
}

// FUNCTION: 0x0056F010
int Gff4::FlatFile::AddSortedTemplate(const unsigned int* def)
{
    OutBuf out;
    void* value = ((Gff4::File*)this)->MakeSortedStruct(&out, *(const AlignedDef*)def);
    std::vector<Template> local;
    std::vector<Template>* vec = (std::vector<Template>*)((char*)this + 0x1c);
    int idx = vec->FUN_004DBA20(value);
    if (idx == -1) {
        if (vec->last == 0) {
            idx = 0;
        } else {
            idx = ((char*)vec->end - (char*)vec->last) >> 5;
        }
        vec->push_back(value);
    }
    return idx;
}


