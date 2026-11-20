class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxLoadQueueEntryMT_LoadVars {
public:
    ~GFxLoadQueueEntryMT_LoadVars();
    GFxLoadQueueEntryMT_LoadVars* vfunction1(unsigned char flags);
};

// FUNCTION: 0x009552E0
GFxLoadQueueEntryMT_LoadVars* GFxLoadQueueEntryMT_LoadVars::vfunction1(unsigned char flags)
{
    this->GFxLoadQueueEntryMT_LoadVars::~GFxLoadQueueEntryMT_LoadVars();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
