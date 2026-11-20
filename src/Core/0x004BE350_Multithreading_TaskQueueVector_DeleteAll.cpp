#include <vector>
namespace Multithreading {
class QueueSlot { public: ~QueueSlot(); };
class TaskQueueVector : public std::vector<void*> { public: void DeleteAll(bool erase); };
}
// FUNCTION: 0x004BE350
void Multithreading::TaskQueueVector::DeleteAll(bool erase)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i) {
        QueueSlot* slot = (QueueSlot*)(*this)[i];
        if (slot != 0) {
            slot->~QueueSlot();
            operator delete(slot);
        }
    }
    if (erase) {
        clear();
        std::vector<void*>().swap(*this);
    } else {
        resize(0, 0);
    }
}
