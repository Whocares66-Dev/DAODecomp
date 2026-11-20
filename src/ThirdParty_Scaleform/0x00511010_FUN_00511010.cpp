namespace ECMemory {
void __cdecl Free(void* p);
}

template<class T>
class GFxLogBase {
public:
    virtual ~GFxLogBase() {}
    GFxLogBase<T>* DeletingDestructor(unsigned char flags);
};

struct GFxLog {};

// FUNCTION: 0x00511010
template<class T>
GFxLogBase<T>* GFxLogBase<T>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<T>::~GFxLogBase();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}

template GFxLogBase<GFxLog>* GFxLogBase<GFxLog>::DeletingDestructor(unsigned char);
