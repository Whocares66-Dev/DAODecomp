void __cdecl operator delete(void*);

class GASFnCall;
template<class T> class GFxLogBase {
public:
    virtual ~GFxLogBase() {}
    GFxLogBase<T>* DeletingDestructor(unsigned char flags);
};

// Scalar deleting destructor of the Scaleform log base (GFxLogBase<GASFnCall>).
// FUNCTION: 0x00931790
GFxLogBase<GASFnCall>* GFxLogBase<GASFnCall>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<GASFnCall>::~GFxLogBase();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
