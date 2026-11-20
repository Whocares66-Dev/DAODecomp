namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    void resize(unsigned int n, T val);
};
}
struct Elem8 { int a, b; Elem8() : a(0), b(0) {} };
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}
// FUNCTION: 0x005E36C0
template<> ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count)
{
    if (count > 0) resize(count, Elem8());
}

