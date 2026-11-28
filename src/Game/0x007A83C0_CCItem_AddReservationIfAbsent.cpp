#include "CCItem.h"
#include "ECBase/ECDynArray.h"

namespace std
{
template <> void vector<unsigned int>::push_back(const unsigned int &value);
}

// FUNCTION: 0x007A83C0
void CCItem::AddReservationIfAbsent(unsigned int id)
{
    if (reservations.IndexOf(id) == -1)
        reservations.push_back(id);
}
