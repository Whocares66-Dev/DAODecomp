struct Elem8 { unsigned lo, hi; };
namespace std {
template<class T> struct vector {
    vector() : myfirst(0), mylast(0), myend(0) {}
    ~vector();
    void resize(unsigned int n, T value);
    int pad;
    T* myfirst;
    T* mylast;
    T* myend;
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}
// FUNCTION: 0x0062D2A0
ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count)
{
    if (count > 0) { Elem8 value = { 0, 0xffffffff }; resize(count, value); }
}

