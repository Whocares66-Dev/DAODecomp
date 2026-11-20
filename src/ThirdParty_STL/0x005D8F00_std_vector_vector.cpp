struct Guard { Guard() {} ~Guard(); };
namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void resize(unsigned int n, T value);
    int _Alval;
    T* first;
    T* last;
    T* _Myend;
    Guard guard;
};
template<> vector<int>::vector(unsigned int count)
    : first(0), last(0), _Myend(0)
{
    if (count > 0) resize(count, 0);
}
}
// FUNCTION: 0x005D8F00 std::vector<int>::vector
template class std::vector<int>;
