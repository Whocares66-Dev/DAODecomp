namespace ECMemory {
void __cdecl Free(void* p);
}

namespace GFxResourceKey {
class KeyInterface {
public:
    virtual ~KeyInterface() {}
    virtual void vfunction1() = 0;
    KeyInterface* vfunction1(unsigned char flags);
};
}

// FUNCTION: 0x0097AE20
GFxResourceKey::KeyInterface* GFxResourceKey::KeyInterface::vfunction1(unsigned char flags) {
    this->GFxResourceKey::KeyInterface::~KeyInterface();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}
