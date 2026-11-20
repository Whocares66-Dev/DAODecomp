// Destructs the load queue entry; frees it when bit 0 of the flag is set.
class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxLoadQueueEntryMT_LoadXML {
public:
    ~GFxLoadQueueEntryMT_LoadXML();
    GFxLoadQueueEntryMT_LoadXML* vfunction1(unsigned char flags);
};

// FUNCTION: 0x00955300
GFxLoadQueueEntryMT_LoadXML* GFxLoadQueueEntryMT_LoadXML::vfunction1(unsigned char flags)
{
    this->GFxLoadQueueEntryMT_LoadXML::~GFxLoadQueueEntryMT_LoadXML();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
