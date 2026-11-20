// Destroys the task object and frees it when bit 0 of the flag is set.
class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxLoadXMLTask {
public:
    ~GFxLoadXMLTask();
    GFxLoadXMLTask* vfunction1(unsigned char flags);
};

// FUNCTION: 0x0094FA20
GFxLoadXMLTask* GFxLoadXMLTask::vfunction1(unsigned char flags)
{
    this->GFxLoadXMLTask::~GFxLoadXMLTask();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
