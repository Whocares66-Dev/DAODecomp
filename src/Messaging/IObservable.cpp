#pragma inline_depth(0)
#include "Messages/IObservable.h"

// Emit the same inline destructor as an out-of-line function in its owning
// unit.
// FUNCTION: 0x00401CA0 Messages::IObservable::~IObservable
namespace
{
template <class T> void DestroyInPlace(T *object)
{
    object->T::~T();
}
template void DestroyInPlace(Messages::IObservable *);
} // namespace
