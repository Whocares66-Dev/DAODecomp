struct ListQueue {
    int unk0;
    int unk4;
    int count;
    unsigned int PopFront();
};

struct CommandPool {
    int unk0;
    int pad1[0x11];
    unsigned short sequence;
    void Release(unsigned int* object);
    void ReleaseQueue(void* listQueue);
};

// FUNCTION: 0x00698420
void CommandPool::ReleaseQueue(void* listQueue)
{
    ListQueue* q = (ListQueue*)listQueue;
    while (q->count != 0) {
        unsigned int item = q->PopFront();
        Release(&item);
    }
}
