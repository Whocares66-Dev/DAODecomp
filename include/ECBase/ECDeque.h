#pragma once
#include <deque>

namespace ECBase
{
// The engine's queue: a std::deque with a PopFront that returns s_default when
// empty (0x004A64F0 for unsigned int; Multithreading::TaskDeque::PopFront is
// the same body).
template <class T> class ECDeque : public std::deque<T>
{
  public:
    T PopFront();
    static T s_default;
};

template <class T> T ECDeque<T>::s_default;
} // namespace ECBase
