struct Guard { Guard() {} ~Guard(); };
struct Elem8 { int d[2]; };
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* _Myend;
    Guard guard;
    vector(unsigned int count);
    void resize(unsigned int count, T val);
};
template<class T> vector<T>::vector(unsigned int count)
    : first(0), last(0), _Myend(0)
{
    if (count > 0) resize(count, T());
}
}
// FUNCTION: 0x005CB950 std::vector<Elem8>::vector
template std::vector<Elem8>::vector(unsigned int);
