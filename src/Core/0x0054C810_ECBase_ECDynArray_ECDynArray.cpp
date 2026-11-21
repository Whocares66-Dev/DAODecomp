struct Elem8 { int a, b; Elem8() : a(0) {} };
struct Guard { Guard() {} ~Guard(); };
namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    void FUN_0054B030(unsigned int count, T value);
    int pad0;
    T* first;
    T* last;
    T* end;
    Guard guard;
};
}
// FUNCTION: 0x0054C810
ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) {
        Elem8 v;
        FUN_0054B030(count, v);
    }
}
