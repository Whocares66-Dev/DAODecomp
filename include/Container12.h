#pragma once
#include "PooledList.h"

// The handle to a pooled list of T pointers: one pointer to the 12-byte list (head, tail, count), allocated by the
// constructor (0x0067A850). AIMaster's event queue (+0x64, CAIEvent), CCArea's expansion list (+0x1BC,
// ExpansionEntry) and PlaceableStateTableCache (PlaceableStateTable) are handles of this kind.
// The members are defined below the class without `inline`: /Ob1 never expands them, every user's object emits its
// own instance, and the linker folded the instances into one body each (the constructor sits among CCArea's
// functions, the destructor among CRules', GetFrontNode / StepForward / RemoveNode among PlaceableStateTable's, the
// rest among AIMaster's; every user calls them there).
template <class T> class Container12
{
  public:
    Container12();                                                      // 0x0067A850
    ~Container12();                                                     // 0x00A2CDA0
    void PushFront(T *value);                                           // 0x0064A580
    void PushBack(T *value);                                            // 0x0064A590
    PooledListNode *InsertAfter(T *value, PooledListNode *afterNode);   // 0x0064A5A0
    PooledListNode *InsertBefore(T *value, PooledListNode *beforeNode); // 0x0064A5B0
    int GetCount();                                                     // 0x0064A5C0
    T *GetNodeValue(PooledListNode *node);                              // 0x0064A5D0
    T *GetFrontValue();                                                 // 0x0064A5E0
    T *StepBack(PooledListNode **iterator);                             // 0x0064A5F0
    PooledListNode *GetBackNode();                                      // 0x0064A600
    int IsEmpty();                                                      // 0x0064A610
    T *PopFront();                                                      // 0x0064A620
    PooledListNode *GetFrontNode();                                     // 0x00A3BB80
    T *StepForward(PooledListNode **iterator);                          // 0x00A3BB90
    T *RemoveNode(PooledListNode *node);                                // 0x00A3BBA0
    PooledList *data;                                                   // +0x0
};

template <class T> Container12<T>::Container12()
{
    data = new PooledList();
}

template <class T> Container12<T>::~Container12()
{
    PooledList *p = data;
    if (p != 0)
    {
        p->Clear();
        delete p;
    }
}

template <class T> void Container12<T>::PushFront(T *value)
{
    data->PushFront(value);
}

template <class T> void Container12<T>::PushBack(T *value)
{
    data->PushBack(value);
}

template <class T> PooledListNode *Container12<T>::InsertAfter(T *value, PooledListNode *afterNode)
{
    return data->InsertAfter(value, afterNode);
}

template <class T> PooledListNode *Container12<T>::InsertBefore(T *value, PooledListNode *beforeNode)
{
    return data->InsertBefore(value, beforeNode);
}

template <class T> int Container12<T>::GetCount()
{
    return data->count;
}

template <class T> T *Container12<T>::GetNodeValue(PooledListNode *node)
{
    return static_cast<T *>(data->GetNodeValue(node));
}

template <class T> T *Container12<T>::GetFrontValue()
{
    PooledList *list = data;
    if (list->head == 0)
    {
        return 0;
    }
    return static_cast<T *>(list->head->value);
}

template <class T> T *Container12<T>::StepBack(PooledListNode **iterator)
{
    return static_cast<T *>(data->StepBack(iterator));
}

template <class T> PooledListNode *Container12<T>::GetBackNode()
{
    return data->tail;
}

template <class T> int Container12<T>::IsEmpty()
{
    return data->head == 0;
}

template <class T> T *Container12<T>::PopFront()
{
    return static_cast<T *>(data->PopFront());
}

template <class T> PooledListNode *Container12<T>::GetFrontNode()
{
    return data->head;
}

template <class T> T *Container12<T>::StepForward(PooledListNode **iterator)
{
    return static_cast<T *>(data->StepForward(iterator));
}

template <class T> T *Container12<T>::RemoveNode(PooledListNode *node)
{
    return static_cast<T *>(data->RemoveNode(node));
}
