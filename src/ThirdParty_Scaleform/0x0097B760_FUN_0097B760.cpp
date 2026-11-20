void operator delete(void*);

class GFxCharacter {};
template<class T> class GFxLogBase {
public:
    virtual ~GFxLogBase() {}
    virtual void vfunction1() = 0;
    GFxLogBase<T>* DeletingDestructor(unsigned char flags);
};

// FUNCTION: 0x0097B760
GFxLogBase<GFxCharacter>* GFxLogBase<GFxCharacter>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<GFxCharacter>::~GFxLogBase();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}