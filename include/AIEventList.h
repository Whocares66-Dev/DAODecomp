#pragma once
// AIEventList: the AI event queue wrapper (AIMaster +0x64, 4 bytes: the head pointer of a Container12). Its
// constructor is Container12's (0x0067A850), run by the base; the methods forward to the list at +0x0
// (0x0064A580 PushFront is `return p->PushFront(a0)`).
#include "Container12.h"

class AIEventList : public Container12 {
public:
    ~AIEventList();                            // out of line (0x0064AF50 and the unwind funclets destroy the queue)
    void PushFront(void* a0);                  // 0x0064A580
    void PushBack(void* a0);                   // 0x0064A590
    void* InsertAfter(void* a0, void* a1);     // 0x0064A5A0
    void* InsertBefore(void* a0, void* a1);    // 0x0064A5B0
    int GetCount();                            // 0x0064A5C0
    void* GetNodeValue(void* a0);              // 0x0064A5D0
    void* GetFrontValue();                     // 0x0064A5E0
    void* StepBack(void** a0);                 // 0x0064A5F0
    int GetBackNode();                         // 0x0064A600
    int IsEmpty();                             // 0x0064A610
    void* PopFront();                          // 0x0064A620
    int GetFrontNode();                        // 0x00A3BB80
    void* StepForward(void** a0);              // 0x00A3BB90
    void* RemoveNode(void* a0);                // 0x00A3BBA0
};
