void __cdecl operator delete(void*);

class GFxLoaderImpl;

template<class T> class GFxLogBase {
public:
    virtual ~GFxLogBase() {}
    GFxLogBase* DeletingDestructor(unsigned char flags);
};

// Scalar deleting destructor of the Scaleform log base (GFxLogBase<GFxLoaderImpl>).
// FUNCTION: 0x009134E0
GFxLogBase<GFxLoaderImpl>* GFxLogBase<GFxLoaderImpl>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<GFxLoaderImpl>::~GFxLogBase();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
