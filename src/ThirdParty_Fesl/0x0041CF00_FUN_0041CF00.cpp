namespace ECMemory {
    void __cdecl Free(void* p);
}

namespace Fesl {
class FeslDate {
public:
    virtual ~FeslDate() {}
    FeslDate* DeletingDestructor(unsigned char flags);
};
}

// FUNCTION: 0x0041CF00
Fesl::FeslDate* Fesl::FeslDate::DeletingDestructor(unsigned char flags) {
    this->FeslDate::~FeslDate();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}
