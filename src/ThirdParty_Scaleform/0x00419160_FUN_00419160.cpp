namespace ECMemory {
void __cdecl Free(void* p);
}

class GAllocator {
public:
    virtual ~GAllocator() {}
    GAllocator* DeletingDestructor(unsigned char flags);
};

// FUNCTION: 0x00419160
GAllocator* GAllocator::DeletingDestructor(unsigned char flags) {
    this->GAllocator::~GAllocator();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}
