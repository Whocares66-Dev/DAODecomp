#include "PCH/CorePCH.h"
#include "ECBase/ECDeque.h"

namespace ECBase
{
template <class T> T ECDeque<T>::s_default;

template <class T> T ECDeque<T>::PopFront()
{
    if (this->empty())
    {
        return s_default;
    }
    const T &value = this->front();
    this->pop_front();
    return value;
}

} // namespace ECBase

// FUNCTION: 0x004A64F0 ECBase::ECDeque<unsigned int>::PopFront
template unsigned int ECBase::ECDeque<unsigned int>::PopFront();
