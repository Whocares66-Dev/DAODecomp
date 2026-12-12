#pragma once
#include <deque>

namespace ECBase
{
// The engine's queue: a std::deque with a PopFront that returns s_default when
// empty. DADM::PacketBuffer * uses 0x004A64F0. Multithreading::TaskDeque
// has the same PopFront body with a different default.
template <class T> class ECDeque : public std::deque<T>
{
  public:
    T PopFront();
    static T s_default;
};

template <class T> T ECDeque<T>::s_default;

template <class T> T ECDeque<T>::PopFront()
{
    if (this->empty())
    {
        return s_default;
    }
    // The game reads the saved slot after pop_front at 0x004A6536. Although
    // pop_front invalidates the reference, VC8 keeps the block allocated
    // and leaves the stored pointer untouched.
    const T &value = this->front();
    this->pop_front();
    return value;
}
} // namespace ECBase
