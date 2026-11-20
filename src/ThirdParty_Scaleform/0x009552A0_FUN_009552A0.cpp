class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxLoadQueueEntryMT {
public:
    ~GFxLoadQueueEntryMT();
    GFxLoadQueueEntryMT* vfunction1(unsigned char flags);
};

// FUNCTION: 0x009552A0
GFxLoadQueueEntryMT* GFxLoadQueueEntryMT::vfunction1(unsigned char flags)
{
    this->GFxLoadQueueEntryMT::~GFxLoadQueueEntryMT();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
