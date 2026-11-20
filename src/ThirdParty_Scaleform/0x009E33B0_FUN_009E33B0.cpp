void __cdecl operator delete(void*);

class GFxVertexInterface {
public:
    virtual ~GFxVertexInterface() {}
    GFxVertexInterface* DeletingDestructor(unsigned char flags);
};

// FUNCTION: 0x009E33B0
GFxVertexInterface* GFxVertexInterface::DeletingDestructor(unsigned char flags) {
    this->GFxVertexInterface::~GFxVertexInterface();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
