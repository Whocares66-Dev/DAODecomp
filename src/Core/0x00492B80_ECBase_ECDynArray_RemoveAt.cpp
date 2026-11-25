// ECDynArray<LockerDownloadRequest>::RemoveAt (the library's OnlineRec48: the 0x48-byte download request, LockerManager
// +0x2914): erases the element at index when the index is in range (the start tested first).
#include "LockerDownloadRequest.h"
#include "ECBase/ECDynArray.h"

template<class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// FUNCTION: 0x00492B80 ECBase::ECDynArray<LockerDownloadRequest>::RemoveAt
template void ECBase::ECDynArray<LockerDownloadRequest>::RemoveAt(unsigned int);
