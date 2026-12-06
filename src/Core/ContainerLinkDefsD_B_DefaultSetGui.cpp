#include "PCH/CorePCH.h"
#include "DefaultSet.h"

namespace Physics
{
class PhysicsActor;
} // namespace Physics

class GuiMovie;

template <class T> DefaultSet<T>::DefaultSet(T defaultValue) : defaultValue(new T(defaultValue))
{
}

template <class T> DefaultSet<T>::~DefaultSet()
{
    delete defaultValue;
}

template <class T> void DefaultSet<T>::Insert(const T *value)
{
    set.insert(*value);
}

template <class T> typename DefaultSet<T>::Iterator DefaultSet<T>::Erase(Iterator &it)
{
    Iterator next;
    if (it.second)
    {
        it.second = false;
        next.first = set.erase(reinterpret_cast<typename Set::iterator &>(it.first));
        if (next.first != set.end())
            next.second = true;
    }
    return next;
}

template DefaultSet<Physics::PhysicsActor *>::DefaultSet(Physics::PhysicsActor *);

template DefaultSet<Physics::PhysicsActor *>::~DefaultSet();

template void DefaultSet<Physics::PhysicsActor *>::Insert(Physics::PhysicsActor *const *);

// Out-of-line pair default constructor (0x005389F0) so DefaultSet<GuiMovie *>::Erase matches 0x00824B30 (110 bytes)
// and folds cleanly with DefaultSet<Physics::PhysicsActor *>::Erase.
template <>
inline __declspec(noinline) std::pair<std::multiset<GuiMovie *>::const_iterator, bool>::pair() : first(), second()
{
}

// FUNCTION: 0x00827A30 DefaultSet<GuiMovie *>::~DefaultSet
template DefaultSet<GuiMovie *>::~DefaultSet();

// The GuiMovie* set's Erase, folded with PhysicsScene's 0x00824B30.
template DefaultSet<GuiMovie *>::Iterator DefaultSet<GuiMovie *>::Erase(Iterator &);
