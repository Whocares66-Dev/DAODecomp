#include <vector>
template<> std::vector<void*>::vector(unsigned int);
namespace Gff4 {
// Reuse the zero-initializing member declaration proven by 0x004860C0.
struct Z { int v; Z() : v(0) {} };
struct Template {
    unsigned int templateId;
    int fieldCount, unk8;
    Z unkC;
    std::vector<void*> fields;
    Template() : templateId(0), fieldCount(0), unk8(0), fields(0) {}
    bool operator==(const Template& o) const { return templateId == o.templateId; }
    bool operator<(const Template& o) const { return templateId < o.templateId; }
};
}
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
        resize(n, Gff4::Template());
}

