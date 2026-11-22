#include "LockerUploadRequest.h"  // verified class header (tools/adopt.py)


extern LockerUploadRequest g_defaultLockerUploadRequest;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void* At(unsigned int index);
};
}

// FUNCTION: 0x00491DA0
void* ECBase::ECDynArray<LockerUploadRequest>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &g_defaultLockerUploadRequest;
}
