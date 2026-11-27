#pragma once
// The AI event queue at AIMaster +0x64 wraps a pooled list through Container12.
#include "Container12.h"

class AIEventList : public Container12 {
public:
    ~AIEventList();                            // Inlined into AIMaster's destructor and unwind funclets.
    void PushFront(void* a0);                  // 0x0064A580
    void PushBack(void* a0);                   // 0x0064A590
    void* InsertAfter(void* a0, void* a1);     // 0x0064A5A0
    void* InsertBefore(void* a0, void* a1);    // 0x0064A5B0
    int GetCount();                            // 0x0064A5C0
    void* GetNodeValue(void* a0);              // 0x0064A5D0
    void* GetFrontValue();                     // 0x0064A5E0
    void* StepBack(void** a0);                 // 0x0064A5F0
    void* GetBackNode();                        // 0x0064A600
    int IsEmpty();                             // 0x0064A610
    void* PopFront();                          // 0x0064A620
    void* GetFrontNode();                       // 0x00A3BB80
    void* StepForward(void** a0);              // 0x00A3BB90
    void* RemoveNode(void* a0);                // 0x00A3BBA0
};
