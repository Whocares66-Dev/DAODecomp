#include "ECBase/ECDynArray.h"
namespace SmartData {
template<class A, class B, class C, class D> class Attribute {
public:
    int pad[4];
};
}

typedef SmartData::Attribute<float, int, int, int> AttrF;

extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x007B27F0
void* ECBase::ECDynArray<AttrF>::At(unsigned int index)
{
    if (index < size()) {
        return &ElementAt(index);
    }
    return &s_default;
}
