#include "Offer.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include <string>




// FUNCTION: 0x0049DA50
void ECBase::ECDynArray<Offer>::Clear(bool release)
{
    std::vector<Offer>& v = *(std::vector<Offer>*)this;
    if (release) {
        v.erase(v.begin(), v.end());
        std::vector<Offer> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) {
            v.resize(0);
        }
    }
}
