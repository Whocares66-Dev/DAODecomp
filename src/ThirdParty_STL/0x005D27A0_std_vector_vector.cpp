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
}
// FUNCTION: 0x005D27A0 std::vector<unsigned char>::vector
std::vector<unsigned char>::vector(unsigned int n)
    : first(0), last(0), _Myend(0)
{
    if (n > 0) resize(n, 0);
}


