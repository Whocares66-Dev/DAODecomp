#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
struct AddInItem {
    int pad[0x74];
};

}

// FUNCTION: 0x004AA9A0
void* ECBase::ECDynArray<ECBase::AddInItem>::At(unsigned int index)
{
    AddInItem* result; if (index < size()) result = &ElementAt(index); else result = &s_default; return result;
}
