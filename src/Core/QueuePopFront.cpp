#include "PCH/CorePCH.h"
#include "Core/ListQueue.h"
#include "ECBase/ECDeque.h"
#include "TwoDimArrayCache.h"

class CAIEvent;

class Command;

namespace GraphicsStructures
{
class ObjectNode;

class ObjectNodeBlueprint;

} // namespace GraphicsStructures
// The queue's PopFront, called out of line (the header declares it without a body): the front element, or the
// fallback when empty. One body in the exe, shared by the pointer and 4-byte element types.

namespace Core
{
template <class T> T ListQueue<T>::PopFront()
{
    if (!this->empty())
    {
        T value = this->std::list<T>::front();
        this->erase(this->begin());
        return value;
    }
    return this->defaultValue;
}

} // namespace Core
template Command *Core::ListQueue<Command *>::PopFront();

template TwoDimArrayCache::Entry *Core::ListQueue<TwoDimArrayCache::Entry *>::PopFront();

template GraphicsStructures::ObjectNode *Core::ListQueue<GraphicsStructures::ObjectNode *>::PopFront();

template GraphicsStructures::ObjectNodeBlueprint *Core::ListQueue<
    GraphicsStructures::ObjectNodeBlueprint *>::PopFront();

template unsigned int Core::ListQueue<unsigned int>::PopFront();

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

// ECDeque's PopFront (DADM.cpp calls it out of line): the static default when empty, else the front element read
// after the pop.

// FUNCTION: 0x005671E0 Core::ListQueue<?>::PopFront
template CAIEvent *Core::ListQueue<CAIEvent *>::PopFront();
