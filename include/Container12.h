#pragma once

class PooledList;
struct PooledListNode;

// The handle to a pooled list: one pointer to the 12-byte list (head, tail, count), allocated by the constructor
// (0x0067A850). AIMaster's event queue (+0x64), CCArea's expansion list (+0x1BC) and PlaceableStateTableCache are
// handles of this kind.
class Container12
{
  public:
    Container12();  // 0x0067A850
    ~Container12(); // 0x00A2CDA0
    void PushFront(void *value);                                // 0x0064A580
    void PushBack(void *value);                                 // 0x0064A590
    PooledListNode *InsertAfter(void *value, PooledListNode *afterNode);  // 0x0064A5A0
    PooledListNode *InsertBefore(void *value, PooledListNode *beforeNode); // 0x0064A5B0
    int GetCount();                                             // 0x0064A5C0
    void *GetNodeValue(PooledListNode *node);                   // 0x0064A5D0
    void *GetFrontValue();                                      // 0x0064A5E0
    void *StepBack(PooledListNode **iterator);                  // 0x0064A5F0
    PooledListNode *GetBackNode();                              // 0x0064A600
    int IsEmpty();                                              // 0x0064A610
    void *PopFront();                                           // 0x0064A620
    PooledListNode *GetFrontNode();                             // 0x00A3BB80
    void *StepForward(PooledListNode **iterator);               // 0x00A3BB90
    void *RemoveNode(PooledListNode *node);                     // 0x00A3BBA0
    PooledList *data; // +0x0
};
