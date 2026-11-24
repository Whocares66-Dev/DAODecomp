#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

class CCItem {
public:
    int pad0[0x6EC / 4];
    ECBase::ECDynArray<unsigned int> reservations;
    void AddReservationIfAbsent(unsigned int id);
};

// FUNCTION: 0x007A83C0
void CCItem::AddReservationIfAbsent(unsigned int id)
{
    if (reservations.IndexOf(id) == -1)
        reservations.push_back(id);
}
