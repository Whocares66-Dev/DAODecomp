// Candidate for 0x0049FAC0 OfferManager::ClearOffers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Offer;

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void Clear(bool release);
};
}

class OfferManager {
public:
    int pad0[0x1C];
    ECBase::ECDynArray<Offer> offers;  // +0x70
    void ClearOffers();
};

// FUNCTION: 0x0049FAC0
void OfferManager::ClearOffers()
{
    offers.Clear(false);
}
