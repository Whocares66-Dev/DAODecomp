#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
bool FUN_004D5150(const int* a, const int* b);
namespace Gff4 {  }
namespace std { template<class T> class vector { public: int storage[4]; bool operator==(void* other); }; }
namespace Gff4 {
struct Template {
    int unk0;
    int pad4[3];
    std::vector<Field> fields;
    bool operator==(const Template& other) {
        return FUN_004D5150(&unk0, &other.unk0) && fields == (void*)&other.fields;
    }
};
}
bool std::vector<Gff4::Field>::operator==(void* other);
// FUNCTION: 0x004DB380 std::_Find<Gff4::Template *,Gff4::Template>
template Gff4::Template* std::_Find(Gff4::Template*, Gff4::Template*, const Gff4::Template&);
