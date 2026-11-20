struct Guard { Guard() {} ~Guard(); };
namespace ECInput { struct Event { int a, b, c, d; Event(); }; }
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
// FUNCTION: 0x0087C8C0 std::vector<ECInput::Event>::vector
std::vector<ECInput::Event>::vector(unsigned int n)
    : first(0), last(0), _Myend(0)
{
    if (n > 0) resize(n, ECInput::Event());
}
