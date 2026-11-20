namespace ECMemory { void __cdecl Free(void*); }

class GFxASMouseListener {
public:
    virtual ~GFxASMouseListener() {}
    GFxASMouseListener* DeletingDestructor(unsigned char flags);
};

// FUNCTION: 0x009BF4E0
GFxASMouseListener* GFxASMouseListener::DeletingDestructor(unsigned char flags) {
    this->GFxASMouseListener::~GFxASMouseListener();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}
