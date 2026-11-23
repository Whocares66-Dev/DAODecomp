#include "Multithreading/ThreadManager.h"
#include "Multithreading/TaskQueue.h"

// FUNCTION: 0x004BE350
void Multithreading::TaskQueueVector::DeleteAll(bool erase)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i) {
        TaskQueue* slot = (*this)[i];
        if (slot != 0) {
            slot->~TaskQueue();
            operator delete(slot);
        }
    }
    if (erase) {
        clear();
        std::vector<TaskQueue*>().swap(*this);
    } else {
        resize(0, 0);
    }
}
