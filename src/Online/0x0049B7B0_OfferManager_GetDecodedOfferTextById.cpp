
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#include "ECBase/ECDynArray.h"

struct Offer {
    ECBase::ECString uid;
    int pad0[0xE];
    int offerId;
    int pad1[0x47];
};
extern "C" void __cdecl _invalid_parameter_noinfo();
class OfferManager {
public:
    int pad0[0x1C];
    ECBase::ECDynArray<Offer> offers70;
    bool GetDecodedOfferTextById(int offerId, void* out);
    void GetDecodedOfferText(Offer* offer, void* out_text);
};
// FUNCTION: 0x0049B7B0
bool OfferManager::GetDecodedOfferTextById(int offerId, void* out) {
    for (unsigned i=0; i < offers70.Count(); ++i) {
        Offer& offer = offers70[i];
        if (offer.offerId == offerId) {
            GetDecodedOfferText(&offer, out);
            return true;
        }
    }
    return false;
}
