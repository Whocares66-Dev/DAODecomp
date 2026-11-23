#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
struct Offer {
    ECBase::ECString uid;
    int pad0[0xE];
    int offerId;
    int pad1[0x47];
};
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned Count() const {
        return this->size();
    }
    __forceinline T& operator[](unsigned i) {
        if (i < Count())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
class AddInsManager {
public:
    void MarkAddInSeen(const ECBase::ECString& uid, bool quiet);
};
extern AddInsManager g_addInsManager;
class OfferManager {
public:
    int pad0[0x1C];
    ECBase::ECDynArray<Offer> offers70;
    void SetOfferSeen(int offerId, bool seen);
};
// FUNCTION: 0x0049A730
void OfferManager::SetOfferSeen(int offerId, bool seen) {
    for (unsigned i=0; i < offers70.Count(); ++i) {
        Offer& offer = offers70[i];
        if (offer.offerId == offerId) {
            g_addInsManager.MarkAddInSeen(offer.uid, seen);
            return;
        }
    }
}

