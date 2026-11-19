// Candidate for 0x0049FAB0 OfferManager::ClearSecondOffers. Check: python tools/daocheck.py <this file>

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
    int pad0[0x20];
    ECBase::ECDynArray<Offer> secondOffers;  // +0x80
    void ClearSecondOffers();
};

// FUNCTION: 0x0049FAB0
void OfferManager::ClearSecondOffers()
{
    secondOffers.Clear(false);
}
