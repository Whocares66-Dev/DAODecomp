// Candidate for 0x004D1F80 Core::ListQueue<?>::ExecuteAndDeleteAll.

namespace ECMemory
{
}

namespace Core
{
class QueueItem
{
  public:
    virtual void Execute();
};

class ListQueue
{
  public:
    int unk0;
    int unk4;
    int size;
    int unk1C;
    int unk20;
    QueueItem *PopFront();
    void ExecuteAndDeleteAll();
};
} // namespace Core

// FUNCTION: 0x004D1F80
void Core::ListQueue::ExecuteAndDeleteAll()
{
    while (this->size != 0)
    {
        Core::QueueItem *item = this->PopFront();
        item->Execute();
        ::operator delete(item);
    }
}
