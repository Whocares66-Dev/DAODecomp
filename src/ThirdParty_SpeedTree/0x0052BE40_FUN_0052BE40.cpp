void __cdecl operator delete(void*);

class CSpeedTreeAllocator {
public:
    virtual ~CSpeedTreeAllocator() {}
    CSpeedTreeAllocator* DeletingDestructor(unsigned char flags);
};

// FUNCTION: 0x0052BE40
CSpeedTreeAllocator* CSpeedTreeAllocator::DeletingDestructor(unsigned char flags) {
    this->CSpeedTreeAllocator::~CSpeedTreeAllocator();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

