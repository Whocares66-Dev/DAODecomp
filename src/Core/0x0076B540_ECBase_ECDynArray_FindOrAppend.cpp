#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

// FUNCTION: 0x0076B540
template<> int ECBase::ECDynArray<unsigned int>::FindOrAppend(const unsigned int& value)
{
    int index = IndexOf(value);
    if (index != -1) {
        return index;
    }
    int result = this->RawFirst() == 0 ? 0 : (int)(this->RawLast() - this->RawFirst());
    this->push_back(value);
    return result;
}
