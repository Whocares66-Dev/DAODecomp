// Candidate for 0x004A5F10 OfferManager::HasOffer.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
struct Offer {
    ECBase::ECString name;
    char pad1C[0x158];
};

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < (this->_Myfirst == 0 ? 0u : (unsigned int)(this->_Mylast - this->_Myfirst))) {
            return ((T* volatile&)this->_Myfirst)[i];
        }
        return s_default;
    }
};
}

class OfferManager;

class OnlineFeatures {
public:
    char pad0[0x6d1c];
    OfferManager* offerMgr;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class OfferManager {
public:
    ECBase::ECDynArray<Offer>* GetOfferList();
    static bool __stdcall HasOffer(int unused, const ECBase::ECString& name);
};

// FUNCTION: 0x004A5F10
bool __stdcall OfferManager::HasOffer(int unused, const ECBase::ECString& name)
{
    bool result = false;
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
        if (features->offerMgr != 0) {
            ECBase::ECDynArray<Offer>* list = features->offerMgr->GetOfferList();
            if (list != 0) {
                for (unsigned int i = 0; i < list->size(); ++i) {
                    if ((*list)[i].name == name) {
                        result = true;
                        break;
                    }
                }
            }
        }
    }
    return result;
}
