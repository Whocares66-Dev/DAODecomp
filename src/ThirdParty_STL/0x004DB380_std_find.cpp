#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
bool FUN_004D5150(const int* a, const int* b);

namespace std {
template<> class vector<Gff4::Field, allocator<Gff4::Field> > {
public:
    bool operator==(void* other);
};
}

namespace Gff4 {
inline bool operator==(const Template& a, const Template& b) {
    return FUN_004D5150(reinterpret_cast<const int*>(&a.templateId), reinterpret_cast<const int*>(&b.templateId)) &&
        *reinterpret_cast<std::vector<Field>*>(const_cast<std::vector<void*>*>(&a.fields)) == (void*)&b.fields;
}
}
// FUNCTION: 0x004DB380 std::_Find<Gff4::Template *,Gff4::Template>
template Gff4::Template* std::_Find(Gff4::Template*, Gff4::Template*, const Gff4::Template&);
