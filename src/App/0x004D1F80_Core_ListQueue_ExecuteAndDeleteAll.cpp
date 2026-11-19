// Candidate for 0x004D1F80 Core::ListQueue<?>::ExecuteAndDeleteAll.

namespace ECMemory {
void __cdecl operator_delete(void* p);
}

namespace Core {
class QueueItem {
public:
    virtual void Execute();
};

class ListQueue {
public:
    int unk0;
    int unk4;
    int size;
    int unk1C;
    int unk20;
    QueueItem* PopFront();
    void ExecuteAndDeleteAll();
};
}

// FUNCTION: 0x004D1F80
void Core::ListQueue::ExecuteAndDeleteAll()
{
    while (this->size != 0) {
        Core::QueueItem* item = this->PopFront();
        item->Execute();
        ECMemory::operator_delete(item);
    }
}
