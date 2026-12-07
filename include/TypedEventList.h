#pragma once
#include "AIEventList.h"

// The element-typed view of an AIEventList: the list stores T pointers (the AI master's queue holds CAIEvent, the
// area's expansion list ExpansionEntry, the placeable state table cache PlaceableStateTable). The calls forward to
// the one set of list functions above.
template <class T> class TypedEventList : public AIEventList
{
  public:
    void PushFront(T *value)
    {
        AIEventList::PushFront(value);
    }
    void PushBack(T *value)
    {
        AIEventList::PushBack(value);
    }
    void *InsertAfter(T *value, void *node)
    {
        return AIEventList::InsertAfter(value, node);
    }
    void *InsertBefore(T *value, void *node)
    {
        return AIEventList::InsertBefore(value, node);
    }
    T *GetNodeValue(void *node)
    {
        return static_cast<T *>(AIEventList::GetNodeValue(node));
    }
    T *GetFrontValue()
    {
        return static_cast<T *>(AIEventList::GetFrontValue());
    }
    T *PopFront()
    {
        return static_cast<T *>(AIEventList::PopFront());
    }
};
