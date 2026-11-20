namespace ECMemory { void __cdecl Free(void*); }
class GFxLoadProcess {};
template<class T> class GFxLogBase {
public:
    virtual ~GFxLogBase() {}
    GFxLogBase<T>* DeletingDestructor(unsigned char flags);
};
// FUNCTION: 0x0091DE10
GFxLogBase<GFxLoadProcess>* GFxLogBase<GFxLoadProcess>::DeletingDestructor(unsigned char flags) {
    this->GFxLogBase<GFxLoadProcess>::~GFxLogBase();
    if (flags & 1) ECMemory::Free(this);
    return this;
}
