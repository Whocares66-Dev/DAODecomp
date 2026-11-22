#include <vector>
// Supply the vector cleanup operation omitted from the minimal declaration.
#define end end; vector(const vector&); void _Tidy() throw(); ~vector() throw() { _Tidy(); }
#include "Gff4/Template.h"
#undef end

inline Gff4::Template::Template(unsigned int id)
    : templateId(id), fieldCount(0), unk8(0), fields(0) {}

template<> void std::vector<Gff4::Template>::resize(unsigned int, Gff4::Template);
namespace ECBase {
// The conditional resize constructor is the ECDynArray wrapper shape;
// the installed VC8 vector(count) constructor calls _Construct_n instead.
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
}
// FUNCTION: 0x004DECD0
template<> ECBase::ECDynArray<Gff4::Template>::ECDynArray(unsigned int n) {
    if (n > 0)
        resize(n, Gff4::Template(0));
}



