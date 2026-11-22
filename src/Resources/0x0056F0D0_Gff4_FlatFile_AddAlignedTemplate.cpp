#include "Gff4/Template.h"

namespace std {
template<> vector<Gff4::Template>::vector(const vector& other);
template<> void vector<Gff4::Template>::_Tidy() throw();
template<> inline vector<Gff4::Template>::vector() {}
template<> inline vector<Gff4::Template>::~vector() { _Tidy(); }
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
    std::vector<Gff4::Template> local;
    return AddSortedTemplate((const unsigned int*)r);
}

