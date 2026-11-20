void __cdecl operator delete(void*);

template <typename T>
class CSSHandler {
public:
    virtual ~CSSHandler() {}
    CSSHandler<T>* DeletingDestructor(unsigned char flags);
};

// FUNCTION: 0x009A8AA0
CSSHandler<wchar_t>* CSSHandler<wchar_t>::DeletingDestructor(unsigned char flags) {
    this->CSSHandler<wchar_t>::~CSSHandler();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
