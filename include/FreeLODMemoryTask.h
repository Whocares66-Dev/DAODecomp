#pragma once
#include "Multithreading/Task.h"

class FreeLODMemoryTask : public Multithreading::Task {
public:
    FreeLODMemoryTask(unsigned int a, unsigned int b);
    virtual int Execute(float unused);  // override slot 2, matched, 0x005D1FC0
    void* poolA;
    void* poolB;
};




