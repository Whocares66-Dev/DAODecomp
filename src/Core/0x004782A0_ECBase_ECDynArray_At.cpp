#include "AddInRecord.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<> class ECDynArray<AddInRecord> {
public:
    void* At(unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline AddInRecord& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    int pad0;
    AddInRecord* first;
    AddInRecord* last;
    static AddInRecord s_default;
};
}

// FUNCTION: 0x004782A0
void* ECBase::ECDynArray<AddInRecord>::At(unsigned int index)
{
    if (first != 0) {
        if (index < size()) {
            return &(*this)[index];
        }
    }
    return &s_default;
}
