#include "AddInRecord.h"
#include "CCModule.h"
#include "ECBase/ECDynArray.h"

struct PRCDownloadingContent;
extern "C" void __cdecl _invalid_parameter_noinfo();

// ECDynArray<AddInRecord>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem> 0x00479930).
template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

struct ECElem12 {
    int pad[3];
};

extern "C" void __cdecl _invalid_parameter_noinfo();



extern int DAT_00C4C0C4;

// From src/Core/0x00474FB0_ECBase_ECDynArray_GetCount.cpp
// FUNCTION: 0x00474FB0 ECBase::ECDynArray<AddInRecord>::GetCount
template unsigned int ECBase::ECDynArray<AddInRecord>::GetCount();

// From src/Core/0x005FFEF0_ECBase_ECDynArray_RemoveAt.cpp
// FUNCTION: 0x005FFEF0
template<> void ECBase::ECDynArray<TagIndexEntry>::RemoveAt(unsigned int index)
{
    if (this->RawFirst() && index < this->size())
        this->erase(this->begin() + index, this->begin() + index + 1);
}

// From src/Core/0x008227D0_ECBase_ECDynArray_At.cpp
// FUNCTION: 0x008227D0 ECBase::ECDynArray<PRCDownloadingContent*>::At
template void* ECBase::ECDynArray<PRCDownloadingContent*>::At(unsigned int n);

// From src/Core/0x00A2F130_ECBase_ECDynArray_Clear.cpp
// FUNCTION: 0x00A2F130
void ECBase::ECDynArray<unsigned int>::Clear()
{
    this->Clear(0);
}

// From src/Core/0x00A47520_ECBase_ECDynArray_At.cpp
// FUNCTION: 0x00A47520
void* ECBase::ECDynArray<ECElem12>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &DAT_00C4C0C4;
}
