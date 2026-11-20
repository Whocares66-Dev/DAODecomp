void __cdecl operator delete(void*);

template<class T>
class GFxLogBase {
public:
    virtual ~GFxLogBase() {}
    GFxLogBase<T>* DeletingDestructor(unsigned char flags);
};

class GFxActionLogger;

// FUNCTION: 0x00934020
GFxLogBase<GFxActionLogger>* GFxLogBase<GFxActionLogger>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<GFxActionLogger>::~GFxLogBase();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
