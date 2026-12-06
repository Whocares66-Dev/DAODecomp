#include "PCH/CorePCH.h"
#include "Core/ListQueue.h"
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

// FUNCTION: 0x005671E0 Core::ListQueue<?>::PopFront
template CAIEvent *Core::ListQueue<CAIEvent *>::PopFront();
