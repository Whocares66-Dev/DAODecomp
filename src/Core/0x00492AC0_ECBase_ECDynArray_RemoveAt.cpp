// ECDynArray<LockerUploadRequest>::RemoveAt (the library's OnlineRec68: the 0x68-byte upload request, LockerManager
// +0x2904): erases the element at index when the index is in range (the start tested first).
#include "LockerUploadRequest.h"
#include "ECBase/ECDynArray.h"

template<class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// FUNCTION: 0x00492AC0 ECBase::ECDynArray<LockerUploadRequest>::RemoveAt
template void ECBase::ECDynArray<LockerUploadRequest>::RemoveAt(unsigned int);
