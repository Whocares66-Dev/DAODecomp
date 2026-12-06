#pragma once
#include <vector>

// Access to the VC8 vector fields used by the checked effect-list traversals.
template <class T> class EffectVectorStorage : public std::vector<T>
{
  public:
    using std::vector<T>::_Myfirst;
    using std::vector<T>::_Mylast;
    using std::vector<T>::_Myend;
    using std::vector<T>::_Tidy;
    EffectVectorStorage()
    {
    }
    explicit EffectVectorStorage(unsigned count) : std::vector<T>(count)
    {
    }
};
