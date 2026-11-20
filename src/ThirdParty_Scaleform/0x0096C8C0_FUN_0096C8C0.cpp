// Destructs the GAS environment object; when bit 0 of the flag argument is set, frees the memory through GMemory.
class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GASEnvironment {
public:
    ~GASEnvironment();
    GASEnvironment* vfunction1(unsigned char flags);
};

// FUNCTION: 0x0096C8C0
GASEnvironment* GASEnvironment::vfunction1(unsigned char flags)
{
    this->GASEnvironment::~GASEnvironment();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}
