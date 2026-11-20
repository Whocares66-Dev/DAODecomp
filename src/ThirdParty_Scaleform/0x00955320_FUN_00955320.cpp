class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxLoadQueueEntryMT_LoadCSS {
public:
    ~GFxLoadQueueEntryMT_LoadCSS();
    GFxLoadQueueEntryMT_LoadCSS* vfunction1(unsigned char flags);
};

// FUNCTION: 0x00955320
GFxLoadQueueEntryMT_LoadCSS* GFxLoadQueueEntryMT_LoadCSS::vfunction1(unsigned char flags)
{
    this->GFxLoadQueueEntryMT_LoadCSS::~GFxLoadQueueEntryMT_LoadCSS();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
