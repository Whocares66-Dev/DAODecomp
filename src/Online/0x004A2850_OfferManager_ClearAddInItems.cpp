// Candidate for 0x004A2850 OfferManager::ClearAddInItems. Check: python tools/daocheck.py <this file>

#include "Legacy/AddInItemStandIns.h"  // verified class header (tools/adopt.py)


void _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int GetCount();
    void RemoveAt(unsigned int index);
};
}

class OfferManager {
public:
    ECBase::ECDynArray<AddInItem> addInItems;  // +0x00
    void ClearContentLists();
    void ClearAddInItems();
};

// FUNCTION: 0x004A2850
void OfferManager::ClearAddInItems()
{
    ClearContentLists();
    while (addInItems.GetCount() > 0) {
        if (addInItems.first != 0) {
            unsigned int n = (unsigned int)(addInItems.last - addInItems.first);
            if (n != 0 && !(n > 0u)) {
                _invalid_parameter_noinfo();
            }
        }
        addInItems.RemoveAt(0);
    }
}
